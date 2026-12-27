.PHONY: run build

BUILD_DIR ?= ./build/ninja
BUILD_LOG ?= /tmp/adan_build.log

run: build
	@./scripts/run.sh "$(BUILD_DIR)"

build:
	@./scripts/build.sh "$(BUILD_DIR)" "$(BUILD_LOG)"
