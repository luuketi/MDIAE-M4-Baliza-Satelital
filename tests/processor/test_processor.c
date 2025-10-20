
//
// Created by lucas on 15/10/25.
//

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../../src/package/package.h"
#include "../../src/processor/processor.h"

// Helper function to create a test file with package records
void create_test_package_file(const char* filename, size_t num_records)
{
    FILE* file = fopen(filename, "wb");
    assert(file != NULL);

    unsigned char record[RECORD_SIZE];

    for (size_t i = 0; i < num_records; i++) {
        memset(record, 0, RECORD_SIZE);

        // Set timestamp at position 9 (big-endian)
        uint32_t timestamp = (uint32_t)(1000 + i * 100); // Increasing timestamps
        record[9] = (timestamp >> 24) & 0xFF;
        record[10] = (timestamp >> 16) & 0xFF;
        record[11] = (timestamp >> 8) & 0xFF;
        record[12] = timestamp & 0xFF;

        // Fill rest with pattern
        for (int j = 13; j < RECORD_SIZE; j++) {
            record[j] = (unsigned char)((i + j) % 256);
        }

        fwrite(record, 1, RECORD_SIZE, file);
    }

    fclose(file);
}

// Helper function to create a test binary file with duplicates
void create_test_binary_file_with_duplicates(const char* filename)
{
    FILE* file = fopen(filename, "wb");
    assert(file != NULL);

    unsigned char record[RECORD_SIZE];
    uint32_t timestamps[] = { 1000, 1000, 2000, 3000, 3000 };
    size_t num_records = sizeof(timestamps) / sizeof(timestamps[0]);

    for (size_t i = 0; i < num_records; i++) {
        memset(record, 0, RECORD_SIZE);

        // Set timestamp at position 9 (big-endian)
        record[9] = (timestamps[i] >> 24) & 0xFF;
        record[10] = (timestamps[i] >> 16) & 0xFF;
        record[11] = (timestamps[i] >> 8) & 0xFF;
        record[12] = timestamps[i] & 0xFF;

        for (int j = 13; j < RECORD_SIZE; j++) {
            record[j] = (unsigned char)((i + j) % 256);
        }

        fwrite(record, 1, RECORD_SIZE, file);
    }

    fclose(file);
}

// Helper function to count CSV data lines
size_t count_csv_data_lines(const char* filename)
{
    FILE* file = fopen(filename, "r");
    assert(file != NULL);

    char line[1024];
    size_t count = 0;

    // Skip header
    fgets(line, sizeof(line), file);

    // Count data lines
    while (fgets(line, sizeof(line), file)) {
        count++;
    }

    fclose(file);
    return count;
}

// Helper function to check if CSV file has expected structure
int verify_csv_output(const char* filename, size_t expected_records)
{
    FILE* file = fopen(filename, "r");
    if (!file)
        return 0;

    char line[1024];
    size_t line_count = 0;


    while (fgets(line, sizeof(line), file)) {
        line_count++;
    }

    fclose(file);

    // Should have header + data records
    return line_count == (expected_records);
}

void test_processor_valid_arguments()
{
    printf("Testing processor with valid arguments...\n");

    const char* input_file = "test_input_valid.bin";
    const char* output_file = "test_output_valid.csv";
    size_t num_records = 5;

    create_test_package_file(input_file, num_records);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);

    assert(verify_csv_output(output_file, num_records + 1));

    struct stat st;
    assert(stat(input_file, &st) == 0);
    assert(st.st_size == (long)(num_records * RECORD_SIZE));

    unlink(input_file);
    unlink(output_file);

    printf("✓ Valid arguments test passed\n");
}

void test_processor_single_record()
{
    printf("Testing processor with single record file...\n");

    const char* input_file = "test_input_single.bin";
    const char* output_file = "test_output_single.csv";
    size_t num_records = 1;

    create_test_package_file(input_file, num_records);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);
    assert(verify_csv_output(output_file, num_records + 1));

    unlink(input_file);
    unlink(output_file);

    printf("✓ Single record test passed\n");
}

void test_processor_multiple_records()
{
    printf("Testing processor with multiple records...\n");

    const char* input_file = "test_input_multiple.bin";
    const char* output_file = "test_output_multiple.csv";
    size_t num_records = 10;

    create_test_package_file(input_file, num_records);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);
    assert(verify_csv_output(output_file, num_records + 1));

    FILE* csv_file = fopen(output_file, "r");
    assert(csv_file != NULL);

    char line[1024];
    size_t data_lines = 0;
    int is_first_line = 1;

    while (fgets(line, sizeof(line), csv_file)) {
        if (is_first_line) {

            assert(strstr(line, "Timestamp") != NULL);
            assert(strstr(line, "sun_vector_x") != NULL);
            assert(strstr(line, "sun_vector_y") != NULL);
            assert(strstr(line, "sun_vector_z") != NULL);
            is_first_line = 0;
        } else {

            data_lines++;
            // Verify each line has the expected format (timestamp + 3 float values)
            int comma_count = 0;
            for (char* p = line; *p; p++) {
                if (*p == ',')
                    comma_count++;
            }
            assert(comma_count == 3); // Should have 3 commas for 4 fields
        }
    }

    fclose(csv_file);
    assert(data_lines == num_records);

    unlink(input_file);
    unlink(output_file);

    printf("✓ Multiple records test passed\n");
}

void test_processor_empty_file()
{
    printf("Testing processor with empty file...\n");

    const char* input_file = "test_input_empty.bin";
    const char* output_file = "test_output_empty.csv";


    FILE* file = fopen(input_file, "wb");
    assert(file != NULL);
    fclose(file);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_FAILURE);


    assert(verify_csv_output(output_file, 0) == 0);

    unlink(input_file);
    unlink(output_file);

    printf("✓ Empty file test passed\n");
}

void test_processor_record_aligned_file()
{
    printf("Testing processor with perfectly record-aligned file...\n");

    const char* input_file = "test_input_aligned.bin";
    const char* output_file = "test_output_aligned.csv";
    size_t num_records = 7;

    create_test_package_file(input_file, num_records);


    struct stat st;
    assert(stat(input_file, &st) == 0);
    assert(st.st_size == (long)(num_records * RECORD_SIZE));
    assert(st.st_size % RECORD_SIZE == 0);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);
    assert(verify_csv_output(output_file, num_records + 1));

    unlink(input_file);
    unlink(output_file);

    printf("✓ Record-aligned file test passed\n");
}

void test_processor_file_sorting_verification()
{
    printf("Testing processor function file sorting verification...\n");

    const char* input_file = "test_input_unsorted.bin";
    const char* output_file = "test_output_sorted.csv";


    FILE* file = fopen(input_file, "wb");
    assert(file != NULL);

    unsigned char record[RECORD_SIZE];
    uint32_t timestamps[] = { 5000, 2000, 8000, 1000, 6000 };
    size_t num_records = sizeof(timestamps) / sizeof(timestamps[0]);

    for (size_t i = 0; i < num_records; i++) {
        memset(record, 0, RECORD_SIZE);

        // Set timestamp at position 9 (big-endian)
        record[9] = (timestamps[i] >> 24) & 0xFF;
        record[10] = (timestamps[i] >> 16) & 0xFF;
        record[11] = (timestamps[i] >> 8) & 0xFF;
        record[12] = timestamps[i] & 0xFF;

        fwrite(record, 1, RECORD_SIZE, file);
    }
    fclose(file);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file };
    int argc = 3;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);


    file = fopen(input_file, "rb");
    assert(file != NULL);

    uint32_t prev_timestamp = 0;
    for (size_t i = 0; i < num_records; i++) {
        fread(record, 1, RECORD_SIZE, file);

        uint32_t timestamp = ((uint32_t)record[9] << 24) | ((uint32_t)record[10] << 16) | ((uint32_t)record[11] << 8) | (uint32_t)record[12];

        printf("Record %zu timestamp: %u\n", i, timestamp);

        if (i > 0) {
            assert(timestamp >= prev_timestamp);
        }
        prev_timestamp = timestamp;
    }

    fclose(file);


    assert(verify_csv_output(output_file, num_records + 1));

    unlink(input_file);
    unlink(output_file);

    printf("✓ File sorting verification test passed\n");
}

void test_processor_remove_duplicates_argument_parsing()
{
    printf("Testing processor argument parsing for --remove-duplicates flag...\n");

    const char* input_file = "test_input_args.bin";
    const char* output_file = "test_output_args.csv";


    create_test_package_file(input_file, 3);


    char* argv_with_flag[] = { "program_name", (char*)input_file, (char*)output_file, "--remove-duplicates" };
    int argc_with_flag = 4;

    int result = process(argc_with_flag, argv_with_flag);
    assert(result == EXIT_SUCCESS);


    assert(verify_csv_output(output_file, 4));

    unlink(input_file);
    unlink(output_file);

    printf("✓ Remove duplicates argument parsing test passed\n");
}

void test_processor_no_duplicates_with_flag()
{
    printf("Testing processor with --remove-duplicates flag but no duplicates...\n");

    const char* input_file = "test_input_no_dups.bin";
    const char* output_file = "test_output_no_dups.csv";


    create_test_package_file(input_file, 5);


    char* argv[] = { "program_name", (char*)input_file, (char*)output_file, "--remove-duplicates" };
    int argc = 4;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);


    assert(verify_csv_output(output_file, 6)); // 5 data records + 1 header

    unlink(input_file);
    unlink(output_file);

    printf("✓ No duplicates with flag test passed\n");
}

void test_processor_consecutive_duplicates()
{
    printf("Testing processor with consecutive duplicates...\n");

    const char* input_file = "test_input_mixed_dups.bin";
    const char* output_file = "test_output_mixed_dups.csv";


    FILE* file = fopen(input_file, "wb");
    assert(file != NULL);

    unsigned char record[RECORD_SIZE];
    uint32_t timestamps[] = { 1000, 1000, 2000, 3000, 3000, 4000 };
    size_t num_records = sizeof(timestamps) / sizeof(timestamps[0]);

    for (size_t i = 0; i < num_records; i++) {
        memset(record, 0, RECORD_SIZE);

        // Set timestamp at position 9 (big-endian)
        record[9] = (timestamps[i] >> 24) & 0xFF;
        record[10] = (timestamps[i] >> 16) & 0xFF;
        record[11] = (timestamps[i] >> 8) & 0xFF;
        record[12] = timestamps[i] & 0xFF;

        // Fill rest with pattern
        for (int j = 13; j < RECORD_SIZE; j++) {
            record[j] = (unsigned char)((i + j) % 256);
        }

        fwrite(record, 1, RECORD_SIZE, file);
    }
    fclose(file);


    char* argv[] = { "program_name", (char*)input_file, (char*)output_file, "--remove-duplicates" };
    int argc = 4;

    int result = process(argc, argv);

    assert(result == EXIT_SUCCESS);


    assert(verify_csv_output(output_file, 5)); // 4 data records + 1 header

    unlink(input_file);
    unlink(output_file);

    printf("✓ Consecutive vs non-consecutive duplicates test passed\n");
}

void test_processor_invalid_remove_duplicates_flag()
{
    printf("Testing processor with invalid --remove-duplicates flag variations...\n");

    const char* input_file = "test_input_invalid_flag.bin";
    const char* output_file = "test_output_invalid_flag.csv";


    create_test_binary_file_with_duplicates(input_file);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file, "--remove-" };
    int argc = 4;

    int result = process(argc, argv);
    assert(result == EXIT_SUCCESS);


    size_t data_lines = count_csv_data_lines(output_file);
    assert(data_lines == 5);

    unlink(output_file);
    printf("✓ Partial flag '--remove-' test passed (kept all records)\n");

    unlink(input_file);

    printf("✓ Invalid remove duplicates flag variations test passed\n");
}

void test_processor_no_sort_flag()
{
    printf("Testing processor with --no-sort flag...\n");

    const char* input_file = "test_input_no_sort.bin";
    const char* output_file = "test_output_no_sort.csv";

    FILE* file = fopen(input_file, "wb");
    assert(file != NULL);

    unsigned char record[RECORD_SIZE];
    uint32_t timestamps[] = { 5000, 2000, 8000, 1000, 6000 };
    size_t num_records = sizeof(timestamps) / sizeof(timestamps[0]);

    for (size_t i = 0; i < num_records; i++) {
        memset(record, 0, RECORD_SIZE);

        // Set timestamp at position 9 (big-endian)
        record[9] = (timestamps[i] >> 24) & 0xFF;
        record[10] = (timestamps[i] >> 16) & 0xFF;
        record[11] = (timestamps[i] >> 8) & 0xFF;
        record[12] = timestamps[i] & 0xFF;

        fwrite(record, 1, RECORD_SIZE, file);
    }
    fclose(file);

    char* argv[] = { "program_name", (char*)input_file, (char*)output_file, "--no-sort" };
    int argc = 4;

    int result = process(argc, argv);
    assert(result == EXIT_SUCCESS);

    file = fopen(input_file, "rb");
    assert(file != NULL);

    for (size_t i = 0; i < num_records; i++) {
        fread(record, 1, RECORD_SIZE, file);
        uint32_t timestamp = ((uint32_t)record[9] << 24) | ((uint32_t)record[10] << 16) |
                           ((uint32_t)record[11] << 8) | (uint32_t)record[12];

        assert(timestamp == timestamps[i]);
    }

    fclose(file);
    assert(verify_csv_output(output_file, num_records + 1));

    unlink(input_file);
    unlink(output_file);

    printf("✓ No sort flag test passed\n");
}


void run_tests_processor()
{
    printf("Running processor function tests...\n\n");

    test_processor_valid_arguments();
    test_processor_single_record();
    test_processor_multiple_records();
    test_processor_empty_file();
    test_processor_record_aligned_file();
    test_processor_file_sorting_verification();
    test_processor_remove_duplicates_argument_parsing();
    test_processor_no_duplicates_with_flag();
    test_processor_consecutive_duplicates();
    test_processor_invalid_remove_duplicates_flag();
	test_processor_no_sort_flag();

	printf("\n✓ All processor function tests passed!\n");
}
