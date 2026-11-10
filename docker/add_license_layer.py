"""Append license/source notices to the existing OCI/Docker save archive.

Preserves original layer bytes and execution configuration. Downloads only
the three pinned upstream files to reconstruct and verify the source patch.
Requires requests for those downloads; no Docker daemon or compiler is used.
"""
import copy
import difflib
import gzip
import hashlib
import io
import json
from pathlib import Path
import tarfile

import requests

ROOT = Path(__file__).resolve().parents[1]
STAGE = ROOT / 'tmp/license_stage'
REV = '93941bb7d0382605754ab1d0912231d72f67ffe6'
IMAGE = ROOT / 'docker/bolt-ext-tsp-refine.tar.gz'
REPORT = ROOT / 'results/licensing_update.json'
assert not REPORT.exists(), 'License update already applied; do not append twice'
STAGE.mkdir(parents=True, exist_ok=True)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def encode_json(data):
    return json.dumps(data, separators=(',', ':'), ensure_ascii=False).encode()


def add_bytes(archive, name, data):
    info = tarfile.TarInfo(name)
    info.size = len(data)
    info.mode = 0o644
    info.mtime = 1794268800  # 2026-11-10 00:00:00 UTC
    archive.addfile(info, io.BytesIO(data))


def notice_free(data):
    lines = data.splitlines(keepends=True)
    start = next(i for i, line in enumerate(lines) if line.startswith('// Modified by myang'))
    assert lines[start + 1].startswith('// Modification notice added 2026-11-10;')
    assert lines[start + 2] == '//\n'
    return ''.join(lines[:start] + lines[start + 3:])


provenance = json.loads((ROOT / 'results/source_provenance.json').read_text())
patch = []
source_hashes = {}
for target, hashes in provenance['files'].items():
    url = f'https://raw.githubusercontent.com/llvm/llvm-project/{REV}/{target}'
    response = requests.get(url, timeout=30)
    response.raise_for_status()
    original = response.content
    assert digest(original) == hashes['upstream_sha256'], target
    local = ROOT / 'src/post_patch' / target
    updated = local.read_text(encoding='utf-8')
    assert digest(notice_free(updated).encode()) == hashes['post_patch_sha256'], target
    old_path = STAGE / 'upstream' / target
    old_path.parent.mkdir(parents=True, exist_ok=True)
    old_path.write_bytes(original)
    patch.append(f'diff --git a/{target} b/{target}\n')
    patch.extend(difflib.unified_diff(original.decode().splitlines(True), updated.splitlines(True),
                                    fromfile='a/' + target, tofile='b/' + target))
    source_hashes[target] = digest(local.read_bytes())
patch_path = ROOT / 'patch/0001-bolt-ext-tsp-refine.patch'
old_patch_sha256 = digest(patch_path.read_bytes())
patch_path.write_bytes(''.join(patch).encode())

sources = json.loads((ROOT / 'LICENSES/upstream_sources.json').read_text())['files']
for upstream, local in [('llvm/LICENSE.TXT', 'LLVM-LICENSE.txt'), ('bolt/LICENSE.TXT', 'BOLT-LICENSE.txt')]:
    assert digest((ROOT / 'LICENSES' / local).read_bytes()) == sources[upstream]['sha256']

payload = {}
for name in ['LICENSE', 'NOTICE', 'THIRD_PARTY_NOTICES.md',
             *[path.relative_to(ROOT).as_posix() for path in sorted((ROOT / 'LICENSES').glob('*'))]]:
    payload['work/' + name] = (ROOT / name).read_bytes()
    payload['usr/local/share/licenses/bolt-ext-tsp-refine/' + name] = (ROOT / name).read_bytes()
payload['work/patch/0001-bolt-ext-tsp-refine.patch'] = patch_path.read_bytes()
for target in provenance['files']:
    payload['work/src/post_patch/' + target] = (ROOT / 'src/post_patch' / target).read_bytes()

layer_stream = io.BytesIO()
with tarfile.open(fileobj=layer_stream, mode='w', format=tarfile.PAX_FORMAT) as layer:
    for name, data in sorted(payload.items()):
        add_bytes(layer, name, data)
layer_data = layer_stream.getvalue()
layer_digest = digest(layer_data)
layer_path = 'blobs/sha256/' + layer_digest
before_hash = digest(IMAGE.read_bytes())
assert before_hash == (ROOT / 'docker/image.sha256').read_text().split()[0]
output = IMAGE.with_name(IMAGE.name + '.assembling')
with tarfile.open(IMAGE, 'r:gz') as original:
    docker_manifest = json.load(original.extractfile('manifest.json'))
    assert len(docker_manifest) == 1
    row = docker_manifest[0]
    original_layers = list(row['Layers'])
    config = json.load(original.extractfile(row['Config']))
    original_config = copy.deepcopy(config)
    original_image_id = 'sha256:' + row['Config'].split('/')[-1]
    config['created'] = '2026-11-10T00:00:00Z'
    config['rootfs']['diff_ids'].append('sha256:' + layer_digest)
    config['history'].append({'created': config['created'],
                              'created_by': 'Add project and LLVM licenses; source comments only'})
    config_data = encode_json(config)
    config_digest = digest(config_data)
    row['Config'] = 'blobs/sha256/' + config_digest
    row['Layers'].append(layer_path)
    descriptor = {'mediaType': 'application/vnd.oci.image.layer.v1.tar',
                  'size': len(layer_data), 'digest': 'sha256:' + layer_digest}
    row.setdefault('LayerSources', {})['sha256:' + layer_digest] = descriptor
    index = json.load(original.extractfile('index.json'))
    old_oci_manifest = 'blobs/sha256/' + index['manifests'][0]['digest'].split(':')[1]
    oci_manifest = json.load(original.extractfile(old_oci_manifest))
    oci_manifest['config'].update(digest='sha256:' + config_digest, size=len(config_data))
    oci_manifest['layers'].append(descriptor)
    oci_data = encode_json(oci_manifest)
    oci_digest = digest(oci_data)
    index['manifests'][0].update(digest='sha256:' + oci_digest, size=len(oci_data))
    repositories = json.load(original.extractfile('repositories'))
    repositories['bolt-ext-tsp-refine']['20261109'] = layer_digest
    replacements = {'manifest.json': encode_json(docker_manifest), 'index.json': encode_json(index),
                    'repositories': encode_json(repositories)}
    additions = {layer_path: layer_data, 'blobs/sha256/' + config_digest: config_data,
                 'blobs/sha256/' + oci_digest: oci_data}
    with output.open('wb') as raw:
        with gzip.GzipFile(fileobj=raw, mode='wb', filename='', mtime=0, compresslevel=6) as gz:
            with tarfile.open(fileobj=gz, mode='w|', format=tarfile.PAX_FORMAT) as dest:
                for member in original:
                    if member.name in replacements:
                        add_bytes(dest, member.name, replacements[member.name])
                    else:
                        dest.addfile(member, original.extractfile(member) if member.isfile() else None)
                for name, data in additions.items():
                    add_bytes(dest, name, data)

with tarfile.open(output, 'r:gz') as check:
    for member in check:
        if member.isfile() and member.name.startswith('blobs/sha256/'):
            assert digest(check.extractfile(member).read()) == member.name.split('/')[-1], member.name
    checked_row = json.load(check.extractfile('manifest.json'))[0]
    checked_config = json.load(check.extractfile(checked_row['Config']))
    assert checked_row['Layers'][:-1] == original_layers
    assert checked_config['config'] == original_config['config']
    assert checked_config['rootfs']['diff_ids'][:-1] == original_config['rootfs']['diff_ids']
new_hash = digest(output.read_bytes())
output.replace(IMAGE)
(ROOT / 'docker/image.sha256').write_bytes(f'{new_hash}  {IMAGE.name}\n'.encode('utf-8'))
report = {'date': '2026-11-10', 'purpose': 'license and source-comment update only',
          'previous_image_sha256': before_hash, 'image_sha256': new_hash,
          'previous_image_id': original_image_id, 'image_id': 'sha256:' + config_digest,
          'image_bytes': IMAGE.stat().st_size, 'original_layers_preserved': original_layers,
          'execution_config_unchanged': True, 'old_patch_sha256': old_patch_sha256,
          'patch_sha256': digest(patch_path.read_bytes()), 'patch_additions': 231,
          'post_notice_source_sha256': source_hashes,
          'layer_payload_sha256': {name: digest(data) for name, data in payload.items()},
          'new_layer_sha256': layer_digest}
REPORT.write_bytes((json.dumps(report, indent=2) + '\n').encode('utf-8'))
parts = []
with IMAGE.open('rb') as stream:
    while data := stream.read(24_000_000):
        name = f'image.part{len(parts):02d}'
        (STAGE / name).write_bytes(data)
        parts.append({'name': name, 'bytes': len(data), 'sha256': digest(data)})
(STAGE / 'parts.json').write_text(json.dumps({'image_sha256': new_hash,
                                           'image_id': report['image_id'], 'parts': parts}, indent=2))
print(json.dumps({key: report[key] for key in ['image_bytes', 'image_sha256', 'image_id', 'patch_additions']}, indent=2))
