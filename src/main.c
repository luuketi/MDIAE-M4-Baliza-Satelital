#include <stdio.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "package/package.h"
#include "sorter/sorter.h"

int main(void) {
    Package package;
    FILE *file = fopen("TITAraw_tlmy.bin", "rb");

    const int fd = open("TITAraw_tlmy.bin", O_RDWR);
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        perror("Error with fstat");
        exit(EXIT_FAILURE);
    }
    close(fd);
    const size_t num_elements = sb.st_size / RECORD_SIZE;
    char buffer[RECORD_SIZE];

    ExternalSorter* sorter = sorter_create("TITAraw_tlmy.bin", RECORD_SIZE, num_elements, binary_package_cmp);
    sorter_run(sorter);
    sorter_destroy(sorter);

    FILE *csv_file = fopen("output.csv", "w");
    export_package_headers_to_csv(csv_file);

    for (size_t i = 0; i < num_elements; i++) {
        fread(buffer, RECORD_SIZE, 1, file);
        read_package_from_bytes(buffer, &package);
        export_package_data_to_csv(&package, csv_file);
        printf("RTC seconds: %u\n", package.platform.rtc_seconds);
        printf("Sun vector: (%f, %f, %f)\n", package.aocs.sun_vector_x, package.aocs.sun_vector_y, package.aocs.sun_vector_z);
        printf("\n");
    }

    fclose(file);
    return 0;
}