.PHONY: all build clean rebuild run configure

BUILD_DIR := build
BUILD_TYPE ?= Debug

all: build

$(BUILD_DIR)/CMakeCache.txt: CMakeLists.txt
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) ..

configure: $(BUILD_DIR)/CMakeCache.txt

build: $(BUILD_DIR)/CMakeCache.txt
	@cmake --build $(BUILD_DIR) -j$$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

clean:
	@rm -rf $(BUILD_DIR)

rebuild: clean build

run: build
	@$(BUILD_DIR)/div0_baremetal