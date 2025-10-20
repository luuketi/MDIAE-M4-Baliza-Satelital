//
// Created by Lucas Paradisi.
//

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../../src/package/package.h"

// Helper function to create test binary data with specific RTC seconds
void create_test_package_bytes(unsigned char* bytes, uint32_t rtc_seconds)
{
    memset(bytes, 0, RECORD_SIZE);

    // Set RTC seconds at the appropriate offset in the Platform structure
    bytes += 9;
    uint32_t* rtc_ptr = (uint32_t*)bytes;
    *rtc_ptr = swap_endian32(rtc_seconds);
}

void test_binary_package_cmp_equal_timestamps()
{
    printf("Testing binary_package_cmp with equal timestamps...\n");

    unsigned char package_a[RECORD_SIZE];
    unsigned char package_b[RECORD_SIZE];

    create_test_package_bytes(package_a, 1000);
    create_test_package_bytes(package_b, 1000);

    const int result = binary_package_cmp(package_a, package_b);
    assert(result == 0);

    printf("✓ Equal timestamps test passed\n");
}

void test_binary_package_cmp_first_earlier()
{
    printf("Testing binary_package_cmp with first package earlier...\n");

    unsigned char package_a[RECORD_SIZE];
    unsigned char package_b[RECORD_SIZE];

    create_test_package_bytes(package_a, 500);
    create_test_package_bytes(package_b, 1000);

    const int result = binary_package_cmp(package_a, package_b);
    assert(result < 0);

    printf("✓ First package earlier test passed\n");
}

void test_binary_package_cmp_first_later()
{
    printf("Testing binary_package_cmp with first package later...\n");

    unsigned char package_a[RECORD_SIZE];
    unsigned char package_b[RECORD_SIZE];

    create_test_package_bytes(package_a, 1500);
    create_test_package_bytes(package_b, 1000);

    const int result = binary_package_cmp(package_a, package_b);
    assert(result > 0);

    printf("✓ First package later test passed\n");
}

void test_binary_package_cmp_zero_timestamps()
{
    printf("Testing binary_package_cmp with zero timestamps...\n");

    unsigned char package_a[RECORD_SIZE];
    unsigned char package_b[RECORD_SIZE];

    create_test_package_bytes(package_a, 0);
    create_test_package_bytes(package_b, 0);

    const int result = binary_package_cmp(package_a, package_b);
    assert(result == 0);

    printf("✓ Zero timestamps test passed\n");
}

void test_binary_package_cmp_same_pointer()
{
    printf("Testing binary_package_cmp with same pointer...\n");

    unsigned char package[RECORD_SIZE];
    create_test_package_bytes(package, 1000);

    const int result = binary_package_cmp(package, package);
    assert(result == 0);

    printf("✓ Same pointer test passed\n");
}

void test_binary_package_cmp_null_pointers()
{
    printf("Testing binary_package_cmp with null pointers...\n");

    unsigned char package[RECORD_SIZE];
    create_test_package_bytes(package, 1000);


    int result1 = binary_package_cmp(NULL, package);
    assert(result1 == 0);


    int result2 = binary_package_cmp(package, NULL);
    assert(result2 == 0);


    int result3 = binary_package_cmp(NULL, NULL);
    assert(result3 == 0);

    printf("✓ Null pointers test passed\n");
}

void run_tests_binary_package_cmp()
{
    printf("Running binary_package_cmp unit tests...\n\n");

    test_binary_package_cmp_equal_timestamps();
    test_binary_package_cmp_first_earlier();
    test_binary_package_cmp_first_later();
    test_binary_package_cmp_zero_timestamps();
    test_binary_package_cmp_same_pointer();
    test_binary_package_cmp_null_pointers();

    printf("\n✓ All binary_package_cmp tests passed!\n");
}
