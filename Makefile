# Small wrapper for CMake

BUILD_DIR = build
BIN_DIR = bin

compile: $(BUILD_DIR) $(BIN_DIR)
	cmake --build $(BUILD_DIR)

$(BUILD_DIR):
	cmake -B $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

