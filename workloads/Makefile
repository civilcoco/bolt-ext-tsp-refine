# Test workloads for the -ext-tsp-refine course project.
# -fno-reorder-blocks-and-partition and --emit-relocs are required by BOLT
# (see bolt/README.md, "Optimizing a binary" section).
# NOTE: use "=" rather than "?=" here. CC is a make built-in default variable
# (already set to "cc"), so "CC ?= clang" would silently keep using cc.
# Command-line overrides still work: make CC=gcc
CC      = gcc
CFLAGS  ?= -O2 -g -fno-inline -fno-reorder-blocks-and-partition \
           -fno-pie -no-pie -Wl,--emit-relocs
BINDIR  ?= bin

.PHONY: all clean
all: $(BINDIR)/bench_skewed $(BINDIR)/bench_flat $(BINDIR)/bench_small $(BINDIR)/bench_branchy $(BINDIR)/bench_footprint

$(BINDIR):
	mkdir -p $(BINDIR)

$(BINDIR)/bench_skewed: bench.c | $(BINDIR)
	$(CC) $(CFLAGS) -DMODE=0 -o $@ $<

$(BINDIR)/bench_flat: bench.c | $(BINDIR)
	$(CC) $(CFLAGS) -DMODE=1 -o $@ $<

$(BINDIR)/bench_small: bench.c | $(BINDIR)
	$(CC) $(CFLAGS) -DMODE=2 -o $@ $<

branchy.c: generate_branchy.py
	python3 generate_branchy.py

$(BINDIR)/bench_branchy: branchy.c | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/bench_footprint: branchy.c | $(BINDIR)
	$(CC) $(CFLAGS) -DFOOTPRINT -o $@ $<

clean:
	rm -f $(BINDIR)/bench_*
