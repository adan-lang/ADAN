.PHONY: run build test

BUILD_DIR ?= ./build/ninja
BUILD_LOG ?= /tmp/adan_build.log
FILE ?= ./tests/hello-world.adn
# Seconds to fuzz for in `make test`.
FUZZ_TIME ?= 30

run: build
	@./scripts/run.sh "$(BUILD_DIR)" "$(FILE)"

build:
	@./scripts/build.sh "$(BUILD_DIR)" "$(BUILD_LOG)"

test:
	@./scripts/build.sh "$(BUILD_DIR)" "$(BUILD_LOG)" adan_tests adan_fuzz
	@./scripts/test.sh "$(BUILD_DIR)" "$(FUZZ_TIME)"
