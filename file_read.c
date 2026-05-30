/*
 * file_read.c
 *
 * Reads a file and prints its contents to stdout
 * using low-level POSIX syscalls (no stdio).
 *
 * read() return values:
 *   > 0  — bytes actually read (may be less than requested)
 *   = 0  — EOF
 *   = -1 — error
 */

#include <fcntl.h>   /* open()            */
#include <unistd.h>  /* read(), write(), close() */

int main()
{
    char buf[100];

    /* open for reading only — no O_CREAT, file must exist */
    int fd = open("hello.txt", O_RDONLY);
    if (fd == -1) {
        write(2, "File open failed\n", 17);  /* fd 2 = stderr */
        return 1;
    }

    int readB;
    /* read() may return less than sizeof(buf) — use readB, not sizeof(buf) */
    while ((readB = read(fd, buf, sizeof(buf))) > 0) {
        write(1, buf, readB);  /* fd 1 = stdout */
    }

    close(fd);
    return 0;
}