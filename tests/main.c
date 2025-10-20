//
// Created by Lucas Paradisi.
//

#include <stdlib.h>

#include "sorter/test_sorter.h"
#include "processor/test_processor.h"
#include "package/test_binary_package_cmp.h"
#include "package/test_read_package_from_bytes.h"
#include "package/test_export_package_to_csv.h"

int main()
{
    run_tests_sorter();
    run_tests_processor();
    run_tests_binary_package_cmp();
    run_tests_read_package_from_bytes();
    run_tests_export_package_to_csv();
    return EXIT_SUCCESS;
}