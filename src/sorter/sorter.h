//
// Created by Lucas Paradisi.
//

#ifndef M4_TP_FINAL_SORTER_H
#define M4_TP_FINAL_SORTER_H

#include <stdio.h>

typedef int (*record_cmp_fn)(const void*, const void*);

typedef struct {
    FILE* file;
    size_t record_size;
    size_t total_records;
    record_cmp_fn cmp;
    unsigned char* tmp1;
    unsigned char* tmp2;
} ExternalSorter;

ExternalSorter* sorter_create(const char* filename, const size_t record_size, const size_t total_records, const record_cmp_fn cmp);

void sorter_run(ExternalSorter* s);

void sorter_destroy(ExternalSorter* s);

#endif // M4_TP_FINAL_SORTER_H