/*
 * redirect_test.c
 *
 * fprintf() can target stdout or stderr explicitly.
 * This allows selective filtering via shell redirection:
 *
 *   ./redirect_test 2>/dev/null   → discard stderr (Only "I am stdout")
 *   ./redirect_test 1>/dev/null   → discard stdout (Only "I am stderr")
 *
 * stdout (fd 1): buffered, for normal output
 * stderr (fd 2): unbuffered, for error/diagnostic messages
 */

#include <stdio.h>

int main() {
    fprintf(stdout, "I am stdout\n");
    fprintf(stderr, "I am stderr\n");
    return 0;
}