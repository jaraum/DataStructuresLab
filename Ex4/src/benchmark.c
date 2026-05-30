#include "benchmark.h"

#include "data_gen.h"
#include "sort.h"

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

typedef void (*SortFunction)(List *list);

typedef struct sort_case {
    const char *name;
    SortFunction sort;
} SortCase;

static const int TEST_SIZES[] = {500, 10000, 50000, 100000};
static const int TEST_SIZE_COUNT = sizeof(TEST_SIZES) / sizeof(TEST_SIZES[0]);

static const SortCase SORT_CASES[] = {
    {"SelectSort", select_sort},
    {"InsertSort", insert_sort},
    {"BubbleSort", bubble_sort},
    {"QuickSort", quick_sort},
    {"MergeSort", merge_sort},
    {"HeapSort", heap_sort},
};
static const int SORT_CASE_COUNT = sizeof(SORT_CASES) / sizeof(SORT_CASES[0]);

static List original_list;
static List work_list;

#ifndef PROJECT_SOURCE_DIR
#define PROJECT_SOURCE_DIR "."
#endif

#ifdef _WIN32
static double now_ms(void) {
    static LARGE_INTEGER frequency;
    static int initialized = 0;
    LARGE_INTEGER counter;

    if (!initialized) {
        QueryPerformanceFrequency(&frequency);
        initialized = 1;
    }

    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1000.0 / (double)frequency.QuadPart;
}
#else
static double now_ms(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}
#endif

void run_benchmarks(void) {
    const char *result_path = PROJECT_SOURCE_DIR "/output/result.csv";
    FILE *file = fopen(result_path, "w");
    if (file == NULL) {
        printf("Cannot open %s for writing.\n", result_path);
        return;
    }

    fprintf(file, "Algorithm");
    printf("%-12s", "Algorithm");
    for (int i = 0; i < TEST_SIZE_COUNT; ++i) {
        fprintf(file, ",%d", TEST_SIZES[i]);
        printf("%12d", TEST_SIZES[i]);
    }
    fprintf(file, "\n");
    printf("\n");

    for (int sort_index = 0; sort_index < SORT_CASE_COUNT; ++sort_index) {
        fprintf(file, "%s", SORT_CASES[sort_index].name);
        printf("%-12s", SORT_CASES[sort_index].name);

        for (int size_index = 0; size_index < TEST_SIZE_COUNT; ++size_index) {
            int n = TEST_SIZES[size_index];
            srand(20260530u + (unsigned int)n);
            generate_random_list(&original_list, n);
            copy_list(&original_list, &work_list);

            double start = now_ms();
            SORT_CASES[sort_index].sort(&work_list);
            double end = now_ms();

            double cost = end - start;
            if (!is_sorted(&work_list)) {
                fprintf(file, ",ERROR");
                printf("%12s", "ERROR");
            } else {
                fprintf(file, ",%.3f", cost);
                printf("%12.3f", cost);
            }
        }

        fprintf(file, "\n");
        printf("\n");
    }

    fclose(file);
    printf("\nResult saved to %s\n", result_path);
}
