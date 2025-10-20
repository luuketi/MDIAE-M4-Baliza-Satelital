//
// Created by Lucas Paradisi.
//

#include <stdlib.h>

#include "sorter/test_sorter.h"
#include "processor/test_processor.h"

int main()
{
    run_tests_sorter();
    run_tests_processor();
    return EXIT_SUCCESS;
}