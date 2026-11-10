"""Verify original evidence, archived ELFs and the submitted Docker payload."""
import csv
import hashlib
import json
from pathlib import Path
import sys
import tarfile
from zipfile import ZipFile

root = Path(__file__).resolve().parents[1]
results = root / 'results'
image = root / 'docker/bolt-ext-tsp-refine.tar.gz'
expected_image = (root / 'docker/image.sha256').read_text().split()[0]
assert hashlib.sha256(image.read_bytes()).hexdigest() == expected_image
evidence = json.loads((results / 'evidence_manifest.json').read_text())
updates = {'README.md'}
with ZipFile(results / 'optimized_binaries.zip') as binaries:
    assert binaries.testzip() is None
    for name, entry in evidence.items():
        if name in updates:
            continue
        path = results / name
        data = path.read_bytes() if path.is_file() else binaries.read(name)
        assert len(data) == entry['bytes'] and hashlib.sha256(data).hexdigest() == entry['sha256'], name
    compact = json.loads((results / 'optimized_binaries_manifest.json').read_text())
    for name, entry in compact['entries'].items():
        assert hashlib.sha256(binaries.read(name)).hexdigest() == entry['sha256'], name

payload = json.loads((results / 'runtime_payload_equivalence.json').read_text())['unchanged_runtime_sha256']
targets = {name.replace('install/', 'usr/local/', 1): digest for name, digest in payload.items()}
license_update = json.loads((results / 'licensing_update.json').read_text())
assert license_update['image_sha256'] == expected_image
smoke = json.loads((results / 'license_image_smoke.json').read_text())
assert smoke['passed'] and not smoke['gpu_requested']
assert smoke['image_sha256'] == expected_image
assert smoke['image_id'] == license_update['image_id']
assert smoke['file_verification']['system_notices_present']
targets.update(license_update['layer_payload_sha256'])
for target, digest in license_update['post_notice_source_sha256'].items():
    assert hashlib.sha256((root / 'src/post_patch' / target).read_bytes()).hexdigest() == digest
for relative in ['LICENSE', 'NOTICE', 'THIRD_PARTY_NOTICES.md',
                 *[path.relative_to(root).as_posix() for path in (root / 'LICENSES').glob('*')]]:
    digest = hashlib.sha256((root / relative).read_bytes()).hexdigest()
    assert targets['work/' + relative] == digest
    assert targets['usr/local/share/licenses/bolt-ext-tsp-refine/' + relative] == digest
for relative in ['patch/0001-bolt-ext-tsp-refine.patch', 'experiment/ext_tsp_score.py',
                 'experiment/edge_tests.py', 'experiment/results/offline_validation.csv',
                 'workloads/branchy.c', 'workloads/bench.c']:
    targets['work/' + relative] = hashlib.sha256((root / relative).read_bytes()).hexdigest()
found = {}
with tarfile.open(image, 'r:gz') as outer:
    manifest = json.load(outer.extractfile('manifest.json'))
    row = next(row for row in manifest if 'bolt-ext-tsp-refine:20261109' in row.get('RepoTags', []))
    assert row['Layers'][:-1] == license_update['original_layers_preserved']
    for layer_name in row['Layers']:
        with tarfile.open(fileobj=outer.extractfile(layer_name), mode='r|') as layer:
            for member in layer:
                name = member.name.removeprefix('./')
                if member.isfile() and name in targets:
                    found[name] = hashlib.sha256(layer.extractfile(member).read()).hexdigest()
assert found == targets, {name: (found.get(name), digest) for name, digest in targets.items() if found.get(name) != digest}
timings = list(csv.DictReader((results / 'timings.csv').open()))
assert len(timings) == 300
for workload in ['skewed', 'flat', 'small', 'branchy', 'footprint']:
    for variant in ['baseline', 'ext_tsp', 'single', 'refined']:
        selected = [row for row in timings if row['workload'] == workload and row['variant'] == variant]
        assert len(selected) == 15 and {int(row['repeat']) for row in selected} == set(range(1, 16))
for filename, field, expected in [('correctness.csv', 'matches_baseline', 150),
                                   ('option_gates.csv', 'matches_ext_tsp', 20)]:
    rows = list(csv.DictReader((results / filename).open()))
    assert len(rows) == expected and all(row[field] == '1' for row in rows)
report = {'image_sha256': expected_image, 'image_bytes': image.stat().st_size,
          'original_evidence_files': len(evidence), 'image_payload_hashes_checked': len(targets),
          'archived_elf_files': len(compact['entries']), 'formal_timing_rows': 300,
          'correctness_rows': 150, 'option_gates': 20, 'passed': True}
report['license_layer_verified'] = True
report['licensed_image_id'] = license_update['image_id']
report['licensed_image_cpu_smoke_passed'] = True
(results / 'delivery_audit.json').write_bytes((json.dumps(report, indent=2) + '\n').encode('utf-8'))
manifest_path = root / 'SHA256SUMS.txt'
if '--seal' in sys.argv:
    lines = []
    for path in sorted(root.rglob('*')):
        relative = path.relative_to(root)
        excluded = any(part in {'.git', '__pycache__', '.venv', 'venv'} for part in relative.parts)
        excluded = excluded or relative.parts[:2] == ('results', 'reproduction')
        excluded = excluded or relative.parts[:1] in [('tmp',), ('build',)]
        excluded = excluded or relative.parts[:2] == ('workloads', 'bin')
        excluded = excluded or path.name == '.env' or path.name.startswith('.env.')
        if not excluded and path.is_file() and path != manifest_path:
            lines.append(hashlib.sha256(path.read_bytes()).hexdigest() + '  ' + path.relative_to(root).as_posix())
    manifest_path.write_bytes(('\n'.join(lines) + '\n').encode('utf-8'))
    report['sealed_files'] = len(lines)
elif manifest_path.exists():
    for line in manifest_path.read_text(encoding='utf-8').splitlines():
        digest, name = line.split('  ', 1)
        assert hashlib.sha256((root / name).read_bytes()).hexdigest() == digest, name
    report['seal_verified'] = True
print(json.dumps(report, indent=2))
