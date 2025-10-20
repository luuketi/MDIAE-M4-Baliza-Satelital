//
// Created by Lucas Paradisi.
//

#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../package/package.h"
#include "../sorter/sorter.h"

void validate_arguments(const int argc, char* argv[])
{
    if (argc < 3) {
        printf("Missing filename\n");
        printf("Usage: %s TITAraw_tlmy.bin output.csv [ --remove-duplicates | --no-sort ]\n", argv[0]);
        exit(EXIT_FAILURE);
    } else if (argc > 4) {
        printf("Too many arguments\n");
        printf("Usage: %s TITAraw_tlmy.bin output.csv [ --remove-duplicates | --no-sort ]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
}

long int get_file_size(const char* filename)
{
    const int fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        perror("Error with fstat");
        exit(EXIT_FAILURE);
    }
    close(fd);
    return sb.st_size;
}

void open_binary_file(const char* filename, FILE** file)
{
    *file = fopen(filename, "rb");
    if (*file == NULL) {
        perror("Error opening binary file");
        exit(EXIT_FAILURE);
    }
}
void open_csv_file(const char* filename, FILE** file)
{
    *file = fopen(filename, "w");
    if (*file == NULL) {
        perror("Error opening csv file");
        exit(EXIT_FAILURE);
    }
}

void read_packages_and_export(const char* input_filename,
    const char* output_filename,
    const size_t num_elements,
    bool remove_duplicates)
{
    FILE *input_file, *csv_file;
    open_binary_file(input_filename, &input_file);
    open_csv_file(output_filename, &csv_file);

    if (export_package_headers_to_csv(csv_file) != 0) {
        perror("Error writing headers to CSV");
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[RECORD_SIZE];
    Package package, previous_package;
    size_t packages_exported = 0;

    for (size_t i = 0; i < num_elements; i++) {
        fread(buffer, RECORD_SIZE, 1, input_file);
        if (read_package_from_bytes(buffer, &package) != 0) {
            perror("Error reading package from file");
            exit(EXIT_FAILURE);
        }

        if (remove_duplicates == false || package_cmp(&package, &previous_package) != 0) {
            if (export_package_data_to_csv(&package, csv_file) != 0) {
                perror("Error writing package to CSV");
                exit(EXIT_FAILURE);
            }
            previous_package = package;
            packages_exported++;
        }
    }

    printf("%ld packages processed\n", num_elements);
    printf("%ld packages exported to CSV\n", packages_exported);

    fclose(input_file);
    fclose(csv_file);
}

void sort_file(const char* filename, const size_t num_elements)
{
    ExternalSorter* sorter = sorter_create(filename, RECORD_SIZE, num_elements, binary_package_cmp);
    if (sorter == NULL) {
        perror("Error creating sorter");
        exit(EXIT_FAILURE);
    }
    sorter_run(sorter);
    sorter_destroy(sorter);
}

int process(const int argc, char* argv[])
{
    validate_arguments(argc, argv);
    const char* input_filename = argv[1];
    const char* output_filename = argv[2];
    const bool remove_duplicates = argc == 4 && strcmp(argv[3], "--remove-duplicates") == 0;
    const bool sort_input_file = !(argc == 4 && strcmp(argv[3], "--no-sort") == 0);

    const long int file_size = get_file_size(input_filename);
    if (file_size == 0) {
        perror("Input file is empty");
        return EXIT_FAILURE;
    }
    const size_t num_elements = file_size / RECORD_SIZE;

    if (sort_input_file) {
        sort_file(input_filename, num_elements);
    }
    read_packages_and_export(input_filename, output_filename, num_elements, remove_duplicates);

    return EXIT_SUCCESS;
}
