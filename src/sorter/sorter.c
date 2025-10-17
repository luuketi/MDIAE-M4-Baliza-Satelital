//
// Created by Lucas Paradisi.
//

#include "sorter.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Read record i from file
static int read_record(const ExternalSorter* s, const size_t i, void* buf)
{
    if (fseek(s->file, i * s->record_size, SEEK_SET) != 0)
        return 0;
    return fread(buf, s->record_size, 1, s->file) == 1;
}

// Write record i into file
static int write_record(const ExternalSorter* s, const size_t i, const void* buf)
{
    if (fseek(s->file, i * s->record_size, SEEK_SET) != 0)
        return 0;
    return fwrite(buf, s->record_size, 1, s->file) == 1;
}

static void swap_records(const ExternalSorter* s, const size_t i, const size_t j)
{
    read_record(s, i, s->tmp1);
    read_record(s, j, s->tmp2);
    write_record(s, i, s->tmp2);
    write_record(s, j, s->tmp1);
}

// Heapify operation (on-disk)
static void heapify(ExternalSorter* s, const size_t n, const size_t i)
{
    size_t largest = i;
    const size_t left = 2 * i + 1;
    const size_t right = 2 * i + 2;

    unsigned char a[s->record_size];
    unsigned char b[s->record_size];

    if (left < n) {
        read_record(s, left, a);
        read_record(s, largest, b);
        if (s->cmp(a, b) > 0)
            largest = left;
    }
    if (right < n) {
        read_record(s, right, a);
        read_record(s, largest, b);
        if (s->cmp(a, b) > 0)
            largest = right;
    }

    if (largest != i) {
        swap_records(s, i, largest);
        heapify(s, n, largest);
    }
}

/*
 *  Public API
 */

// Create a new external sorter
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

// Perform in-place heapsort
void sorter_run(ExternalSorter* s)
{
    if (!s || s->total_records <= 1) {
        return;
    }

    const size_t n = s->total_records;

    // Build heap
    for (long i = n / 2 - 1; i >= 0; i--)
        heapify(s, n, i);

    // Extract elements one by one
    for (size_t i = n - 1; i > 0; i--) {
        swap_records(s, 0, i);
        heapify(s, i, 0);
    }

    // Ensure data is written to disk
    fflush(s->file);
}

// Destroy the external sorter and free resources
void sorter_destroy(ExternalSorter* s)
{
    if (!s)
        return;
    fclose(s->file);
    free(s->tmp1);
    free(s->tmp2);
    free(s);
}
