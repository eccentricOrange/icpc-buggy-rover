#include <stdio.h>
#include "buggy-rover.h"
#include <time.h>

void read_test_data(RoverMemory* memory) {
    scanf("%d %d", &memory->r, &memory->c);
    for (int i = 0; i < memory->r; i++) {
        scanf("%s", memory->layout[i]);
    }
    scanf("%s", memory->sequence);
}


int main() {
    RoverMemory memory;
    clock_t start, end;

    read_test_data(&memory);

    start = clock();
    int min_changes = calculate_min_changes(&memory);
    end = clock();

    printf("%d\n", min_changes);
    printf("Time taken: %lf us\n", (double)(end - start) * 1e6 / CLOCKS_PER_SEC);

    return 0;
}
