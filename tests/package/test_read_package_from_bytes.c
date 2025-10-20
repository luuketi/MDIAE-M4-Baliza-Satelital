//
// Created by Lucas Paradisi.
//

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../../src/package/package.h"

// Helper function to create test package bytes with known values
void create_test_package_bytes_detailed(unsigned char* bytes,
    uint32_t rtc_seconds, int16_t sun_x,
    int16_t sun_y, int16_t sun_z)
{
    memset(bytes, 0, RECORD_SIZE);

    // rtc_seconds is at position 9
    bytes[9] = (rtc_seconds >> 24) & 0xFF;
    bytes[10] = (rtc_seconds >> 16) & 0xFF;
    bytes[11] = (rtc_seconds >> 8) & 0xFF;
    bytes[12] = rtc_seconds & 0xFF; // LSB last

    // Skip 64 bytes from beginning
    int sun_vector_pos = 64;

    // sun_vector_x
    bytes[sun_vector_pos] = (sun_x >> 8) & 0xFF;
    bytes[sun_vector_pos + 1] = sun_x & 0xFF;

    // sun_vector_y
    bytes[sun_vector_pos + 2] = (sun_y >> 8) & 0xFF;
    bytes[sun_vector_pos + 3] = sun_y & 0xFF;

    // sun_vector_z
    bytes[sun_vector_pos + 4] = (sun_z >> 8) & 0xFF;
    bytes[sun_vector_pos + 5] = sun_z & 0xFF;
}

void test_read_package_from_bytes_valid_data()
{
    printf("Testing read_package_from_bytes with valid data...\n");

    unsigned char test_bytes[RECORD_SIZE];
    Package package;

    // Create test data: rtc_seconds=1000, sun vectors as raw int16 values
    create_test_package_bytes_detailed(test_bytes, 1000, 16384, 8192, -4096);

    int result = read_package_from_bytes(test_bytes, &package);
    printf("Function returned: %d\n", result);


    assert(result == 0);

    assert(package.platform.rtc_seconds == 1000);
    assert(package.aocs.sun_vector_x == 1.0f); // 16384 / 16384 = 1.0
    assert(package.aocs.sun_vector_y == 0.5f); // 8192 / 16384 = 0.5
    assert(package.aocs.sun_vector_z == -0.25f); // -4096 / 16384 = -0.25

    printf("✓ Valid data test passed\n");
}

void test_read_package_from_bytes_null_bytes()
{
    printf("Testing read_package_from_bytes with null bytes pointer...\n");

    Package package;

    int result = read_package_from_bytes(NULL, &package);
    printf("Function returned with NULL bytes: %d\n", result);


    assert(result == 1);

    printf("✓ Null bytes pointer test passed\n");
}

void test_read_package_from_bytes_null_package()
{
    printf("Testing read_package_from_bytes with null package pointer...\n");

    unsigned char test_bytes[RECORD_SIZE];
    create_test_package_bytes_detailed(test_bytes, 1000, 16384, 8192, -4096);

    int result = read_package_from_bytes(test_bytes, NULL);
    printf("Function returned with NULL package: %d\n", result);


    assert(result == 1);

    printf("✓ Null package pointer test passed\n");
}

void test_read_package_from_bytes_both_null()
{
    printf("Testing read_package_from_bytes with both null pointers...\n");

    int result = read_package_from_bytes(NULL, NULL);
    printf("Function returned with both NULL: %d\n", result);


    assert(result == 1);

    printf("✓ Both null pointers test passed\n");
}

void test_read_package_from_bytes_zero_data()
{
    printf("Testing read_package_from_bytes with zero-filled data...\n");

    unsigned char test_bytes[RECORD_SIZE];
    Package package;

    memset(test_bytes, 0, RECORD_SIZE);

    int result = read_package_from_bytes(test_bytes, &package);
    printf("Function returned with zero data: %d\n", result);


    assert(result == 0);


    assert(package.platform.rtc_seconds == 0);
    assert(package.aocs.sun_vector_x == 0.0f);
    assert(package.aocs.sun_vector_y == 0.0f);
    assert(package.aocs.sun_vector_z == 0.0f);

    printf("✓ Zero data test passed\n");
}

void test_read_package_from_bytes_consistency()
{
    printf("Testing read_package_from_bytes consistency...\n");

    unsigned char test_bytes[RECORD_SIZE];
    Package package1, package2;

    create_test_package_bytes_detailed(test_bytes, 2000, 32768, -16384, 8192);


    int result1 = read_package_from_bytes(test_bytes, &package1);
    int result2 = read_package_from_bytes(test_bytes, &package2);

    printf("First read returned: %d, Second read returned: %d\n", result1,
        result2);


    assert(result1 == 0);
    assert(result2 == 0);


    int cmp_result = package_cmp(&package1, &package2);
    printf("Package comparison result: %d\n", cmp_result);
    assert(cmp_result == 0);

    printf("✓ Consistency test passed\n");
}

void test_read_package_from_bytes_different_data()
{
    printf("Testing read_package_from_bytes with different data sets...\n");

    unsigned char test_bytes1[RECORD_SIZE];
    unsigned char test_bytes2[RECORD_SIZE];
    Package package1, package2;

    create_test_package_bytes_detailed(test_bytes1, 1000, 16384, 8192, -4096);
    create_test_package_bytes_detailed(test_bytes2, 2000, -16384, -8192, 4096);

    int result1 = read_package_from_bytes(test_bytes1, &package1);
    int result2 = read_package_from_bytes(test_bytes2, &package2);

    printf("First read returned: %d, Second read returned: %d\n", result1,
        result2);


    assert(result1 == 0);
    assert(result2 == 0);


    int cmp_result = package_cmp(&package1, &package2);
    printf("Package comparison result: %d (should be non-zero)\n", cmp_result);
    assert(cmp_result != 0);

    printf("✓ Different data test passed\n");
}

void run_tests_read_package_from_bytes()
{
    printf("Running read_package_from_bytes tests...\n\n");

    test_read_package_from_bytes_valid_data();
    test_read_package_from_bytes_null_bytes();
    test_read_package_from_bytes_null_package();
    test_read_package_from_bytes_both_null();
    test_read_package_from_bytes_zero_data();
    test_read_package_from_bytes_consistency();
    test_read_package_from_bytes_different_data();

    printf("\n✓ All read_package_from_bytes tests passed!\n");
}
