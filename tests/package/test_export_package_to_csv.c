//
// Created by Lucas Paradisi.
//

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../src/package/package.h"

// Helper function to create a test package with known values
Package create_test_package(uint32_t rtc_seconds, float sun_x, float sun_y,
    float sun_z)
{
    Package package;
    package.platform.rtc_seconds = rtc_seconds;
    package.aocs.sun_vector_x = sun_x;
    package.aocs.sun_vector_y = sun_y;
    package.aocs.sun_vector_z = sun_z;
    return package;
}

// Helper function to read file content into a string
char* read_file_content(const char* filename)
{
    FILE* file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* content = malloc(length + 1);
    if (content) {
        fread(content, 1, length, file);
        content[length] = '\0';
    }

    fclose(file);
    return content;
}

void test_export_package_headers_to_csv()
{
    printf("Testing export_package_headers_to_csv...\n");

    const char* test_filename = "test_headers.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);

    assert(export_package_headers_to_csv(file) == 0);
    fclose(file);


    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("Headers written: %s", content);


    const char* expected_header = "Timestamp,sun_vector_x,sun_vector_y,sun_vector_z\n";
    assert(strcmp(content, expected_header) == 0);

    free(content);
    unlink(test_filename);

    printf("✓ Headers export test passed\n");
}

void test_export_package_headers_to_csv_null_file()
{
    printf("Testing export_package_headers_to_csv with NULL file...\n");

    assert(export_package_headers_to_csv(NULL) == 1);

    printf("✓ NULL file test passed (no crash)\n");
}

void test_export_package_data_to_csv_basic()
{
    printf("Testing export_package_data_to_csv with basic data...\n");

    const char* test_filename = "test_data_basic.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);

    // Create test package with timestamp 1609459200 (2021-01-01 00:00:00 UTC)
    Package package = create_test_package(1609459200, 1.0f, 0.5f, -0.25f);

    export_package_data_to_csv(&package, file);
    fclose(file);

    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("Data written: %s", content);

    assert(strstr(content, "2021-01-01T00:00:00") != NULL); // Timestamp
    assert(strstr(content, "1.000000") != NULL); // sun_vector_x
    assert(strstr(content, "0.500000") != NULL); // sun_vector_y
    assert(strstr(content, "-0.250000") != NULL); // sun_vector_z

    free(content);
    unlink(test_filename);

    printf("✓ Basic data export test passed\n");
}

void test_export_package_data_to_csv_zero_timestamp()
{
    printf("Testing export_package_data_to_csv with zero timestamp...\n");

    const char* test_filename = "test_data_zero.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);

    // Create test package with timestamp 0 (1970-01-01 00:00:00 UTC)
    Package package = create_test_package(0, 0.0f, 0.0f, 0.0f);

    export_package_data_to_csv(&package, file);
    fclose(file);

    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("Data written: %s", content);

    assert(strstr(content, "1970-01-01T00:00:00") != NULL);
    assert(strstr(content, "0.000000") != NULL);

    free(content);
    unlink(test_filename);

    printf("✓ Zero timestamp test passed\n");
}

void test_export_package_data_to_csv_extreme_values()
{
    printf("Testing export_package_data_to_csv with extreme values...\n");

    const char* test_filename = "test_data_extreme.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);


    Package package = create_test_package(2147483647, 999.999f, -999.999f, 0.000001f);

    export_package_data_to_csv(&package, file);
    fclose(file);


    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("Data written: %s", content);



    assert(strstr(content, "999.999") != NULL);
    assert(strstr(content, "-999.999") != NULL);

    free(content);
    unlink(test_filename);

    printf("✓ Extreme values test passed\n");
}

void test_export_package_data_to_csv_multiple_packages()
{
    printf("Testing export_package_data_to_csv with multiple packages...\n");

    const char* test_filename = "test_data_multiple.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);


    export_package_headers_to_csv(file);


    Package package1 = create_test_package(1609459200, 1.0f, 0.0f, 0.0f);
    Package package2 = create_test_package(1609459260, 0.0f, 1.0f, 0.0f);
    Package package3 = create_test_package(1609459320, 0.0f, 0.0f, 1.0f);

    export_package_data_to_csv(&package1, file);
    export_package_data_to_csv(&package2, file);
    export_package_data_to_csv(&package3, file);

    fclose(file);


    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("Multiple packages written:\n%s", content);

    // Count the number of lines (should be 4: 1 header + 3 data lines)
    int line_count = 0;
    char* line = strtok(content, "\n");
    while (line != NULL) {
        line_count++;
        line = strtok(NULL, "\n");
    }

    assert(line_count == 4);

    free(content);
    unlink(test_filename);

    printf("✓ Multiple packages test passed\n");
}

void test_export_package_data_to_csv_null_package()
{
    printf("Testing export_package_data_to_csv with NULL package...\n");

    const char* test_filename = "test_data_null_package.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);

    assert(export_package_data_to_csv(NULL, file) == 1);

    fclose(file);
    unlink(test_filename);

    printf("✓ NULL package test passed (no crash)\n");
}

void test_export_package_data_to_csv_null_file()
{
    printf("Testing export_package_data_to_csv with NULL file...\n");

    Package package = create_test_package(1609459200, 1.0f, 0.5f, -0.25f);

    assert(export_package_data_to_csv(&package, NULL) == 1);

    printf("✓ NULL file test passed (no crash)\n");
}

void test_csv_format_consistency()
{
    printf("Testing CSV format consistency...\n");

    const char* test_filename = "test_format_consistency.csv";
    FILE* file = fopen(test_filename, "w");
    assert(file != NULL);


    export_package_headers_to_csv(file);
    Package package = create_test_package(1609459200, 1.234f, -5.678f, 9.012f);
    export_package_data_to_csv(&package, file);

    fclose(file);


    char* content = read_file_content(test_filename);
    assert(content != NULL);

    printf("CSV content:\n%s", content);

    // Check that both lines have the same number of commas
    char* first_line = strtok(content, "\n");
    char* second_line = strtok(NULL, "\n");

    assert(first_line != NULL);
    assert(second_line != NULL);

    // Count commas in each line
    int header_commas = 0, data_commas = 0;
    for (char* p = first_line; *p; p++) {
        if (*p == ',')
            header_commas++;
    }
    for (char* p = second_line; *p; p++) {
        if (*p == ',')
            data_commas++;
    }

    printf("Header commas: %d, Data commas: %d\n", header_commas, data_commas);
    assert(header_commas == data_commas);
    assert(header_commas == 3); // Should have 3 commas for 4 fields

    free(content);
    unlink(test_filename);

    printf("✓ CSV format consistency test passed\n");
}

void run_tests_export_package_to_csv()
{
    printf("Running export package to CSV tests...\n\n");

    test_export_package_headers_to_csv();
    test_export_package_headers_to_csv_null_file();
    test_export_package_data_to_csv_basic();
    test_export_package_data_to_csv_zero_timestamp();
    test_export_package_data_to_csv_extreme_values();
    test_export_package_data_to_csv_multiple_packages();
    test_export_package_data_to_csv_null_package();
    test_export_package_data_to_csv_null_file();
    test_csv_format_consistency();

    printf("\n✓ All export package to CSV tests passed!\n");
}
