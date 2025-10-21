
//
// Created by Lucas Paradisi.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "package.h"

/**
 * Swaps the byte order of a 16-bit unsigned integer
 * Converts between little-endian and big-endian formats
 * @param val The 16-bit value to swap
 * @return The byte-swapped value
 */
uint16_t swap_endian16(const uint16_t val)
{
    return (val << 8) | (val >> 8);
}

/**
 * Swaps the byte order of a 32-bit unsigned integer
 * Converts between little-endian and big-endian formats
 * @param val The 32-bit value to swap
 * @return The byte-swapped value
 */
uint32_t swap_endian32(const uint32_t val)
{
    return ((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00) | ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000);
}

/**
 * Reads platform data from a byte array and populates a Platform structure
 * @param bytes Pointer to the byte array containing platform data
 * @param platform Pointer to the Platform structure to populate
 */
void read_platform_from_bytes(const void* bytes, Platform* platform)
{
    // Skip id and uptime fields
    bytes += 6;

    memcpy(&platform->rtc_seconds, bytes, sizeof(uint32_t));
    platform->rtc_seconds = swap_endian32(platform->rtc_seconds);
}

/**
 * Reads AOCS (Attitude and Orbit Control System) data from a byte array
 * Extracts sun vector components (x, y, z) and converts them to float values
 * @param bytes Pointer to the byte array containing AOCS data
 * @param aocs Pointer to the AOCS structure to populate
 */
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

/**
 * Reads a complete telemetry package from a byte array
 * Extracts platform and AOCS data while skipping unused fields
 * @param bytes Pointer to the byte array containing the complete package
 * @param package Pointer to the Package structure to populate
 * @return 0 on success, 1 on error
 */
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

/**
 * Comparison function for sorting binary package data
 * Used with qsort() to sort packages by timestamp
 * @param a Pointer to first binary package data
 * @param b Pointer to second binary package data
 * @return Negative if a < b, 0 if equal, positive if a > b
 */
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

/**
 * Compares two Package structures by their timestamp
 * @param pkg1 Pointer to the first package
 * @param pkg2 Pointer to the second package
 * @return Difference in RTC seconds (pkg1 - pkg2)
 */
int package_cmp(const Package* pkg1, const Package* pkg2)
{
    return pkg1->platform.rtc_seconds - pkg2->platform.rtc_seconds;
}

/**
 * Exports CSV headers to a file
 * Writes the column names for the telemetry data output
 * @param file Pointer to the output file
 * @return 0 on success, 1 on error
 */
int export_package_headers_to_csv(FILE* file)
{
    if (file == NULL) {
        perror("Error in export_package_headers_to_csv with NULL file");
        return 1;
    }
    fprintf(file, "Timestamp,sun_vector_x,sun_vector_y,sun_vector_z\n");
    return 0;
}

/**
 * Exports a single package's data to CSV format
 * Converts timestamp to ISO 8601 format and writes all telemetry values
 * @param package Pointer to the package to export
 * @param file Pointer to the output file
 * @return 0 on success, 1 on error
 */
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
