.PHONY: run build

BUILD_DIR ?= ./build/ninja
BUILD_LOG ?= /tmp/adan_build.log
FILE ?= ./tests/hello-world.adn

run: build
	@./scripts/run.sh "$(BUILD_DIR)" "$(FILE)"

build:
	@./scripts/build.sh "$(BUILD_DIR)" "$(BUILD_LOG)"
