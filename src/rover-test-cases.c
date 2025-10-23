#include <stdio.h>
#include <time.h>
#include "buggy-rover.h"

#define TEST_CASES 3

const RoverMemory test_cases[TEST_CASES] = {

    [0] = {
        .r = 5,
        .c = 3,
        .layout = {
            "#..",
            "...",
            "...",
            "...",
            ".S.",
        },
        .sequence = "NNEN",
        .min_changes = 1,
    },

    [1] = {
        .r = 3,
        .c = 5,
        .layout = {
            ".###.",
            "....#",
            ".S...",
        },
        .sequence = "NEESNS",
        .min_changes = 0,
    },

    [2] = {
        .r = 3,
        .c = 3,
        .layout = {
            "...",
            "...",
            "S#.",
        },
        .sequence = "NEESNNWWSENESS",
        .min_changes = 4,
    },

};

int run_test_case(const RoverMemory* test_case) {
    return calculate_min_changes(test_case) == test_case->min_changes;
}

char* run_test_cases() {
    int test_result;
    clock_t start, end;

    for (int i = 0; i < TEST_CASES; i++) {
        
        start = clock();
        test_result = run_test_case(&test_cases[i]);
        end = clock();

        double time_spent = (double)(end - start) * 1e6 / CLOCKS_PER_SEC;

        if (test_result) {
            printf("[PASS] Test case %d passed in %lf microseconds.\n", i+1, time_spent);
        } else {
            printf("[FAIL] Test case %d failed.\n", i+1);
            return "Some test cases failed.";
        }
        
    }

    return "All test cases passed.";
}

int main() {
    char* result = run_test_cases();
    printf("%s\n", result);
    return 0;
}