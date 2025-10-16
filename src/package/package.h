//
// Created by lucas on 16/10/25.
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

#endif //M4_TP_FINAL_PACKAGE_H