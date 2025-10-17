//
// Created by Lucas Paradisi.
//

#include "test_sorter.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../src/sorter/sorter.h"

int int_compare(const void* a, const void* b)
{
    const int* ia = (const int*)a;
    const int* ib = (const int*)b;
    return (*ia > *ib) - (*ia < *ib);
}

void create_test_file(const char* filename, const int* data, size_t count)
{
    FILE* file = fopen(filename, "wb");
    assert(file != NULL);

    size_t written = fwrite(data, sizeof(int), count, file);
    assert(written == count);

    fclose(file);
}

int* read_test_file(const char* filename, size_t count)
{
    FILE* file = fopen(filename, "rb");
    if (!file)
        return NULL;

    int* data = malloc(count * sizeof(int));
    if (!data) {
        fclose(file);
        return NULL;
    }

    size_t read_count = fread(data, sizeof(int), count, file);
    fclose(file);

    if (read_count != count) {
        free(data);
        return NULL;
    }

    return data;
}

int is_sorted(const int* arr, size_t count)
{
    for (size_t i = 1; i < count; i++) {
        if (arr[i - 1] > arr[i]) {
            return 0;
        }
    }
    return 1;
}

void test_sorter_create_valid_input()
{
    printf("Testing sorter_create with valid input...\n");

    const char* test_filename = "test_create_valid.bin";
    int test_data[] = { 5, 2, 8, 1, 9 };
    size_t count = sizeof(test_data) / sizeof(test_data[0]);

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);

    assert(sorter != NULL);
    assert(sorter->file != NULL);
    assert(sorter->record_size == sizeof(int));
    assert(sorter->total_records == count);
    assert(sorter->cmp == int_compare);
    assert(sorter->tmp1 != NULL);
    assert(sorter->tmp2 != NULL);

    sorter_destroy(sorter);
    unlink(test_filename);

    printf("✓ Valid input test passed\n");
}

void test_sorter_create_null_filename()
{
    printf("Testing sorter_create with NULL filename...\n");

    ExternalSorter* sorter = sorter_create(NULL, sizeof(int), 5, int_compare);

    assert(sorter == NULL);

    printf("✓ NULL filename test passed\n");
}

void test_sorter_create_nonexistent_file()
{
    printf("Testing sorter_create with nonexistent file...\n");

    ExternalSorter* sorter = sorter_create("nonexistent_file_12345.bin", sizeof(int), 5, int_compare);

    assert(sorter == NULL);

    printf("✓ Nonexistent file test passed\n");
}

void test_sorter_create_zero_record_size()
{
    printf("Testing sorter_create with zero record size...\n");

    const char* test_filename = "test_create_zero_size.bin";
    int test_data[] = { 1, 2, 3 };
    create_test_file(test_filename, test_data, 3);

    ExternalSorter* sorter = sorter_create(test_filename, 0, 3, int_compare);

    assert(sorter == NULL);

    unlink(test_filename);

    printf("✓ Zero record size test passed\n");
}

void test_sorter_create_zero_records()
{
    printf("Testing sorter_create with zero records...\n");

    const char* test_filename = "test_create_zero_records.bin";
    FILE* file = fopen(test_filename, "wb");
    fclose(file);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), 0, int_compare);

    if (sorter != NULL) {
        assert(sorter->total_records == 0);
        sorter_destroy(sorter);
    }

    unlink(test_filename);

    printf("✓ Zero records test passed\n");
}

void test_sorter_create_null_compare_function()
{
    printf("Testing sorter_create with NULL compare function...\n");

    const char* test_filename = "test_create_null_cmp.bin";
    int test_data[] = { 1, 2, 3 };
    create_test_file(test_filename, test_data, 3);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), 3, NULL);

    assert(sorter == NULL);

    unlink(test_filename);

    printf("✓ NULL compare function test passed\n");
}

void test_sorter_run_valid_data()
{
    printf("Testing sorter_run with valid data...\n");

    const char* test_filename = "test_run_valid.bin";
    int test_data[] = { 5, 2, 8, 1, 9, 3, 7, 4, 6 };
    size_t count = sizeof(test_data) / sizeof(test_data[0]);

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);
    assert(sorter != NULL);

    sorter_run(sorter);

    int* sorted_data = read_test_file(test_filename, count);
    assert(sorted_data != NULL);

    printf("Original: ");
    for (size_t i = 0; i < count; i++) {
        printf("%d ", test_data[i]);
    }
    printf("\nSorted:   ");
    for (size_t i = 0; i < count; i++) {
        printf("%d ", sorted_data[i]);
    }
    printf("\n");

    assert(is_sorted(sorted_data, count));

    free(sorted_data);
    sorter_destroy(sorter);
    unlink(test_filename);

    printf("✓ Valid data sorting test passed\n");
}

void test_sorter_run_single_element()
{
    printf("Testing sorter_run with single element...\n");

    const char* test_filename = "test_run_single.bin";
    int test_data[] = { 42 };
    size_t count = 1;

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);
    assert(sorter != NULL);

    sorter_run(sorter);

    int* result_data = read_test_file(test_filename, count);
    assert(result_data != NULL);
    assert(result_data[0] == 42);

    free(result_data);
    sorter_destroy(sorter);
    unlink(test_filename);

    printf("✓ Single element test passed\n");
}

void test_sorter_run_already_sorted()
{
    printf("Testing sorter_run with already sorted data...\n");

    const char* test_filename = "test_run_sorted.bin";
    int test_data[] = { 1, 2, 3, 4, 5 };
    size_t count = sizeof(test_data) / sizeof(test_data[0]);

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);
    assert(sorter != NULL);

    sorter_run(sorter);

    int* result_data = read_test_file(test_filename, count);
    assert(result_data != NULL);
    assert(is_sorted(result_data, count));

    for (size_t i = 0; i < count; i++) {
        assert(result_data[i] == test_data[i]);
    }

    free(result_data);
    sorter_destroy(sorter);
    unlink(test_filename);

    printf("✓ Already sorted test passed\n");
}

void test_sorter_run_reverse_sorted()
{
    printf("Testing sorter_run with reverse sorted data...\n");

    const char* test_filename = "test_run_reverse.bin";
    int test_data[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    size_t count = sizeof(test_data) / sizeof(test_data[0]);

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);
    assert(sorter != NULL);

    sorter_run(sorter);

    int* sorted_data = read_test_file(test_filename, count);
    assert(sorted_data != NULL);
    assert(is_sorted(sorted_data, count));

    for (size_t i = 0; i < count; i++) {
        assert(sorted_data[i] == (int)(i + 1));
    }

    free(sorted_data);
    sorter_destroy(sorter);
    unlink(test_filename);

    printf("✓ Reverse sorted test passed\n");
}

void test_sorter_run_duplicates()
{
    printf("Testing sorter_run with duplicate values...\n");

    const char* test_filename = "test_run_duplicates.bin";
    int test_data[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3 };
    size_t count = sizeof(test_data) / sizeof(test_data[0]);

    create_test_file(test_filename, test_data, count);

    ExternalSorter* sorter = sorter_create(test_filename, sizeof(int), count, int_compare);
    assert(sorter != NULL);

    sorter_run(sorter);

    int* sorted_data = read_test_file(test_filename, count);
    assert(sorted_data != NULL);
    assert(is_sorted(sorted_data, count));

    printf("Sorted with duplicates: ");
    for (size_t i = 0; i < count; i++) {
        printf("%d ", sorted_data[i]);
    }
    printf("\n");

    free(sorted_data);
    sorter_destroy(sorter);
    unlink(test_filename);
    printf("✓ Duplicate values test passed\n");
}

void run_tests_sorter()
{
    printf("Running sorter unit tests...\n\n");

    test_sorter_create_valid_input();
    test_sorter_create_null_filename();
    test_sorter_create_nonexistent_file();
    test_sorter_create_zero_record_size();
    test_sorter_create_zero_records();
    test_sorter_create_null_compare_function();
    test_sorter_run_valid_data();
    test_sorter_run_single_element();
    test_sorter_run_already_sorted();
    test_sorter_run_reverse_sorted();
    test_sorter_run_duplicates();

    printf("\n✓ All sorter tests passed!\n");
}
