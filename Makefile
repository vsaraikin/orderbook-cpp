.PHONY: help build test clean run demo

BUILD_DIR := build
BUILD_TYPE := Release
CMAKE_FLAGS := -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

help:
	@echo "Available targets:"
	@echo "  make build     - Build the project"
	@echo "  make test      - Run tests"
	@echo "  make demo      - Run demo"
	@echo "  make run       - Alias for demo"
	@echo "  make clean     - Clean build"

build:
	cmake -B $(BUILD_DIR) $(CMAKE_FLAGS)
	cmake --build $(BUILD_DIR)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

demo: build
	./$(BUILD_DIR)/demo

run: demo

clean:
	rm -rf $(BUILD_DIR)
