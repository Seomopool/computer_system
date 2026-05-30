/*
 * cache_test.c
 * Performance Comparison: Row-major vs. Column-major Memory Access
 *
 * C stores 2D arrays in row-major order (consecutive elements share a row).
 * Accessing in column-major order causes frequent cache misses,
 * as each access jumps N * sizeof(int) bytes — far exceeding a cache line.
 */

#include <stdio.h>
#include <time.h>

#define N 4096

int arr[N][N];

int main() {
    clock_t start, end;
    long long sum = 0;

    // 행 우선 (cache friendly)
    start = clock();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += arr[i][j];
    end = clock();
    printf("Row-major:    %ld ms\n", (end - start) * 1000 / CLOCKS_PER_SEC);

    sum = 0;

    // 열 우선 (cache unfriendly)
    start = clock();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += arr[j][i];
    end = clock();
    printf("Column-major: %ld ms\n", (end - start) * 1000 / CLOCKS_PER_SEC);

    return 0;
}