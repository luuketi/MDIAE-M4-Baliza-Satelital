.DEFAULT_GOAL := help

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
BUILD_DIR = build
COVERAGE_DIR = coverage

MAIN_SRC = src/main.c
PACKAGE_SRC = src/package/package.c src/sorter/sorter.c src/processor/processor.c
TEST_SRC = tests/main.c tests/sorter/test_sorter.c tests/processor/test_processor.c tests/package/test_binary_package_cmp.c tests/package/test_export_package_to_csv.c tests/package/test_read_package_from_bytes.c

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(COVERAGE_DIR):
	@mkdir -p $(COVERAGE_DIR)

# Build main application
main: $(BUILD_DIR) $(MAIN_SRC) $(PACKAGE_SRC)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/main $(MAIN_SRC) $(PACKAGE_SRC)
	@echo ""
	@echo "Run: ./$(BUILD_DIR)/main input_file.bin output_file.csv"

# Build and run all tests
tests: $(BUILD_DIR) $(COVERAGE_DIR) $(TEST_SRC) $(PACKAGE_SRC)
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage -Isrc -o $(BUILD_DIR)/tests $(TEST_SRC)  $(PACKAGE_SRC)
	@echo "=== Running All Tests ==="
	@./$(BUILD_DIR)/tests
	gcov $(MAIN_SRC) $(PACKAGE_SRC) || gcovr --html --html-details --output $(COVERAGE_DIR)/coverage.html --exclude tests/

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(COVERAGE_DIR)

format:
	clang-format -i --style=Webkit $$(find src tests -name "*.c" -o -name "*.h")

# Help target
help:
	@echo "Available targets:"
	@echo "  main   - Build the main application"
	@echo "  tests  - Build and run all tests"
	@echo "  clean  - Remove all build artifacts"
	@echo "  format - Format the source code using clang-format"
	@echo "  help   - Show this help message"

.PHONY: main tests clean help format
