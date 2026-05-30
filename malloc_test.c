/*
 * malloc_test.c
 *
 * Demonstrates that glibc malloc uses different syscalls
 * depending on allocation size:
 *   - Small allocation  (<  ~128KB): brk()  — extends the heap
 *   - Large allocation  (>= ~128KB): mmap() — maps an anonymous region
 *
 * Observe with: strace ./malloc_test 2>&1 | grep -E "brk|mmap"
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== malloc(100) ===\n");
    int *a = malloc(100);      // small: allocated via brk()
    printf("=== malloc(200000) ===\n");
    int *b = malloc(200000);   // large: allocated via mmap()
    free(a);
    free(b);
    return 0;
}