//
// Created by Lucas Paradisi.
//

#ifndef M4_TP_FINAL_PACKAGE_H
#define M4_TP_FINAL_PACKAGE_H

#include <stdint.h>

#define RECORD_SIZE 113

typedef struct {
    uint32_t rtc_seconds;
} Platform;

typedef struct {
    float sun_vector_x;
    float sun_vector_y;
    float sun_vector_z;
} AOCS;

typedef struct {
    Platform platform;
    AOCS aocs;
} Package;

int read_package_from_bytes(const void* bytes, Package* package);

int binary_package_cmp(const void* a, const void* b);

int package_cmp(const Package* pkg1, const Package* pkg2);

int export_package_headers_to_csv(FILE* file);

int export_package_data_to_csv(const Package* package, FILE* filename);

uint16_t swap_endian16(const uint16_t val);

uint32_t swap_endian32(const uint32_t val);

#endif // M4_TP_FINAL_PACKAGE_H