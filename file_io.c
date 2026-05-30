/*
 * file_io.c
 *
 * Low-level file I/O using POSIX syscalls directly,
 * bypassing the stdio library (no printf, no fopen).
 *
 * File descriptors:
 *   0 = stdin, 1 = stdout, 2 = stderr (reserved by OS)
 *   3+ = user-opened files (fd assigned by open())
 *
 * Flags:
 *   O_WRONLY — open for writing only
 *   O_CREAT  — create file if it doesn't exist
 *   0644     — permissions: rw-r--r--
 */

#include <fcntl.h>   /* open()            */
#include <unistd.h>  /* read(), write(), close() */

int main()
{
    /* open(): returns a file descriptor (int), or -1 on failure */
    int fd = open("hello3.txt", O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        write(2, "File Open Failed\n", 16);  /* fd 2 = stderr */
        return 1;
    }

    /* write(fd, buf, n): writes n bytes from buf to fd */
    char msg[] = "hello world\n";
    write(fd, msg, 11);

    /* close(): releases the file descriptor */
    close(fd);

    return 0;
}