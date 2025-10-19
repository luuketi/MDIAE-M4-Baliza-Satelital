CC = gcc
CFLAGS = -Wall -Wextra -std=c99
BUILD_DIR = build

MAIN_SRC = src/main.c
PACKAGE_SRC = src/package/package.c src/sorter/sorter.c src/processor/processor.c
TEST_SRC = tests/main.c tests/sorter/test_sorter.c

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

main: $(BUILD_DIR) $(MAIN_SRC) $(PACKAGE_SRC)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/main $(MAIN_SRC) $(PACKAGE_SRC)
	@echo ""
	@echo "Run: ./$(BUILD_DIR)/main"

# Build and run all tests
tests: $(BUILD_DIR) $(TEST_SRC) $(PACKAGE_SRC)
	$(CC) $(CFLAGS) -Isrc -o $(BUILD_DIR)/tests $(TEST_SRC)  $(PACKAGE_SRC)
	@echo "=== Running All Tests ==="
	@./$(BUILD_DIR)/tests
