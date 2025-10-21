//
// Created by Lucas Paradisi.
//

#include "sorter.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Reads a record from the file at the specified index into the buffer
 * @param s Pointer to the ExternalSorter structure
 * @param i Index of the record to read (0-based)
 * @param buf Buffer to store the read record
 * @return 1 on success, 0 on failure
 */
static int read_record(const ExternalSorter* s, const size_t i, void* buf)
{
    if (fseek(s->file, i * s->record_size, SEEK_SET) != 0)
        return 0;
    return fread(buf, s->record_size, 1, s->file) == 1;
}

/**
 * Writes a record to the file at the specified index from the buffer
 * @param s Pointer to the ExternalSorter structure
 * @param i Index where to write the record (0-based)
 * @param buf Buffer containing the record data to write
 * @return 1 on success, 0 on failure
 */
static int write_record(const ExternalSorter* s, const size_t i, const void* buf)
{
    if (fseek(s->file, i * s->record_size, SEEK_SET) != 0)
        return 0;
    return fwrite(buf, s->record_size, 1, s->file) == 1;
}

/**
 * Swaps two records in the file
 * @param s Pointer to the ExternalSorter structure
 * @param i Index of the first record to swap
 * @param j Index of the second record to swap
 */
static void swap_records(const ExternalSorter* s, const size_t i, const size_t j)
{
    read_record(s, i, s->tmp1);
    read_record(s, j, s->tmp2);
    write_record(s, i, s->tmp2);
    write_record(s, j, s->tmp1);
}

/**
 * Performs heapify operation on a subtree rooted at index i
 * Maintains the max-heap property by comparing parent with children
 * and recursively fixing violations. Used in heapsort algorithm.
 * @param s Pointer to the ExternalSorter structure
 * @param n Size of the heap (number of elements to consider)
 * @param i Root index of the subtree to heapify
 */
static void heapify(ExternalSorter* s, const size_t n, const size_t i)
{
    size_t largest = i;
    const size_t left = 2 * i + 1;
    const size_t right = 2 * i + 2;

    unsigned char a[s->record_size];
    unsigned char b[s->record_size];

    // Check if left child is larger than root
    if (left < n) {
        read_record(s, left, a);
        read_record(s, largest, b);
        if (s->cmp(a, b) > 0)
            largest = left;
    }

    // Check if right child is larger than current largest
    if (right < n) {
        read_record(s, right, a);
        read_record(s, largest, b);
        if (s->cmp(a, b) > 0)
            largest = right;
    }

    // If largest is not root, swap and continue heapifying
    if (largest != i) {
        swap_records(s, i, largest);
        heapify(s, n, largest);
    }
}

/*
 *  Public API
 */

/**
 * Creates a new external sorter for sorting large files on disk
 * @param filename Path to the file to be sorted
 * @param record_size Size of each record in bytes
 * @param total_records Total number of records in the file
 * @param cmp Comparison function for ordering records
 * @return Pointer to ExternalSorter on success, NULL on failure
 */
ExternalSorter* sorter_create(const char* filename, const size_t record_size, const size_t total_records, const record_cmp_fn cmp)
{
    if (!filename || record_size == 0 || total_records == 0 || !cmp) {
        return NULL;
    }

    ExternalSorter* s = malloc(sizeof(ExternalSorter));
    if (!s) {
        return NULL;
    }

    s->file = fopen(filename, "r+b");
    if (!s->file) {
        free(s);
        return NULL;
    }

    s->record_size = record_size;
    s->cmp = *cmp;
    s->tmp1 = malloc(record_size);
    s->tmp2 = malloc(record_size);
    s->total_records = total_records;

    if (!s->tmp1 || !s->tmp2) {
        fclose(s->file);
        free(s->tmp1);
        free(s->tmp2);
        free(s);
        return NULL;
    }

    return s;
}

/**
 * Performs in-place heapsort on the file
 * Implements the heapsort algorithm by first building a max-heap,
 * then repeatedly extracting the maximum element and placing it
 * at the end of the sorted portion
 * @param s Pointer to the ExternalSorter structure
 */
void sorter_run(ExternalSorter* s)
{
    if (!s || s->total_records <= 1) {
        return;
    }

    const size_t n = s->total_records;

    // Build max-heap from bottom up
    for (long i = n / 2 - 1; i >= 0; i--)
        heapify(s, n, i);

    // Extract elements one by one from heap
    for (size_t i = n - 1; i > 0; i--) {
        // Move current root (maximum) to end
        swap_records(s, 0, i);
        // Restore heap property for reduced heap
        heapify(s, i, 0);
    }

    // Ensure all data is written to disk
    fflush(s->file);
}

/**
 * Destroys the external sorter and frees all allocated resources
 * @param s Pointer to the ExternalSorter structure to destroy
 */
void sorter_destroy(ExternalSorter* s)
{
    if (!s)
        return;
    fclose(s->file);
    free(s->tmp1);
    free(s->tmp2);
    free(s);
}
