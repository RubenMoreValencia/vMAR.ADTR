CC ?= cc
AR ?= ar
CFLAGS ?= -std=c2x -O2 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS ?= -Iinclude
LDFLAGS ?=
LDLIBS ?= -lm

SOURCES := src/model.c src/transformations.c src/metrics.c src/graph.c src/dynamics.c src/ffi.c src/maturity.c src/maturity_science.c src/trajectory.c src/trajectory_sha256.c src/trajectory_archive.c src/relational_network.c src/network_science.c src/engine_observation.c src/engine_observation_v2.c src/consumer.c
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  SHARED_EXT := dylib
  SHARED_FLAGS := -dynamiclib
else
  SHARED_EXT := so
  SHARED_FLAGS := -shared
endif

.PHONY: all check shared emit clean
all: build/libvmar_adtr.a

build:
	mkdir -p build

build/%.o: src/%.c $(wildcard src/*.h include/vmar_adtr/*.h) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/libvmar_adtr.a: $(OBJECTS)
	$(AR) rcs $@ $^

build/test_adtr: tests/test_adtr.c tests/fixture.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/test_dynamics: tests/test_dynamics.c tests/fixture_f3.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/test_ffi: tests/test_ffi.c tests/fixture_f3.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/emit_adtr_f3: tests/emit_adtr_f3.c tests/fixture_f3.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/emit_adtr_f2: tests/emit_adtr_f2.c tests/fixture.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/example_adtr_f2: examples/c/01_referential_network.c build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/example_adtr_f3: examples/c/02_dynamic_coupling.c build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/example_adtr_ffi: examples/consumer_cmake/main.c build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

build/libvmar_adtr.$(SHARED_EXT): $(SOURCES) $(wildcard src/*.h include/vmar_adtr/*.h) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC $(SHARED_FLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

shared: build/libvmar_adtr.$(SHARED_EXT)
check: build/test_adtr build/test_dynamics build/test_ffi
	./build/test_adtr
	./build/test_dynamics
	./build/test_ffi
emit: build/emit_adtr_f2
	./build/emit_adtr_f2 > build/adtr_f2_c.csv

.PHONY: emit-f3
emit-f3: build/emit_adtr_f3
	./build/emit_adtr_f3 > build/adtr_f3_c.csv

# Nondefault only: explicit clean may remove generated build products.
clean:
	$(RM) $(OBJECTS) build/libvmar_adtr.a build/libvmar_adtr.$(SHARED_EXT) build/test_adtr build/test_dynamics build/test_ffi build/emit_adtr_f2 build/emit_adtr_f3 build/example_adtr_f2 build/example_adtr_f3 build/example_adtr_ffi

build/test_maturity: tests/test_maturity.c tests/fixture.h include/vmar_adtr/maturity.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@
.PHONY: check-f6
check-f6: check build/test_maturity
	./build/test_maturity

build/test_maturity_science: tests/test_maturity_science.c include/vmar_adtr/maturity_science.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@
.PHONY: check-f6-final
check-f6-final: check-f6 build/test_maturity_science
	./build/test_maturity_science

.PHONY: check-f7
check-f7: check-f6-final build/test_trajectory
	./build/test_trajectory
build/test_trajectory: tests/test_trajectory.c include/vmar_adtr/trajectory.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: check-f7-final
check-f7-final: check-f7 build/test_trajectory_archive
	./build/test_trajectory_archive
build/test_trajectory_archive: tests/test_trajectory_archive.c include/vmar_adtr/trajectory_archive.h build/libvmar_adtr.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libvmar_adtr.a $(LDFLAGS) $(LDLIBS) -o $@
