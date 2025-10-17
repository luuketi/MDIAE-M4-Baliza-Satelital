//
// Created by Lucas Paradisi.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "package.h"

uint16_t swap_endian16(const uint16_t val)
{
    return (val << 8) | (val >> 8);
}

uint32_t swap_endian32(const uint32_t val)
{
    return ((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00) | ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000);
}

void read_platform_from_bytes(const void* bytes, Platform* platform)
{
    // Skip id and uptime fields
    bytes += 6;

    memcpy(&platform->rtc_seconds, bytes, sizeof(uint32_t));
    platform->rtc_seconds = swap_endian32(platform->rtc_seconds);
}

void read_aocs_from_bytes(const void* bytes, AOCS* aocs)
{
    int16_t temp;

    // Skip id and mode fields
    bytes += 6;

    memcpy(&temp, bytes, sizeof(int16_t));
    temp = (int16_t)swap_endian16(temp);
    aocs->sun_vector_x = (float)temp / 16384.;
    bytes += 2;

    memcpy(&temp, bytes, sizeof(int16_t));
    temp = (int16_t)swap_endian16(temp);
    aocs->sun_vector_y = (float)temp / 16384.;
    bytes += 2;

    memcpy(&temp, bytes, sizeof(int16_t));
    temp = (int16_t)swap_endian16(temp);
    aocs->sun_vector_z = (float)temp / 16384.;
}

int read_package_from_bytes(const void* bytes, Package* package)
{
    if (bytes == NULL || package == NULL) {
        return 1;
    }
    // Skip id field
    bytes += 3;

    read_platform_from_bytes(bytes, &package->platform);

    // Skip unread fields
    // Platform data is 18 bytes
    // Memory data is 6 bytes
    // CDH is 7 bytes
    // Power data is 18 bytes
    // Thermal data is 6 bytes
    bytes += 55;

    read_aocs_from_bytes(bytes, &package->aocs);

    return 0;
}

int binary_package_cmp(const void* a, const void* b)
{
    if (!a || !b) {
        return 0;
    }

    Package pkg_a, pkg_b;
    read_package_from_bytes(a, &pkg_a);
    read_package_from_bytes(b, &pkg_b);

    return package_cmp(&pkg_a, &pkg_b);
}

int package_cmp(const Package* pkg1, const Package* pkg2)
{
    return pkg1->platform.rtc_seconds - pkg2->platform.rtc_seconds;
}

int export_package_headers_to_csv(FILE* file)
{
    if (file == NULL) {
        perror("Error in export_package_headers_to_csv with NULL file");
        return 1;
    }
    fprintf(file, "Timestamp,sun_vector_x,sun_vector_y,sun_vector_z\n");
    return 0;
}

int export_package_data_to_csv(const Package* package, FILE* file)
{
    if (package == NULL || file == NULL) {
        perror("Error in export_package_data_to_csv with NULL parameter");
        return 1;
    }
    time_t temp;
    temp = package->platform.rtc_seconds;
    const struct tm* time_info_utc = gmtime(&temp);
    char buffer_utc[20];
    strftime(buffer_utc, sizeof(buffer_utc), "%Y-%m-%dT%H:%M:%S", time_info_utc);
    fprintf(file, "%s,%f,%f,%f\n", buffer_utc, package->aocs.sun_vector_x,
        package->aocs.sun_vector_y, package->aocs.sun_vector_z);
    return 0;
}
