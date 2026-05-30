/*
 * pipe_fork.c
 *
 * Demonstrates inter-process communication (IPC) using pipe() + fork().
 * Parent writes a message; child reads and prints it.
 *
 * pipe(p) creates two connected file descriptors:
 *   p[0] — read end
 *   p[1] — write end
 *
 * Each process must close the end it does not use —
 * otherwise the read end never receives EOF.
 *
 *   Parent: close(p[0]) → write(p[1]) → close(p[1]) → wait()
 *   Child:  close(p[1]) → read(p[0])  → write(stdout) → close(p[0])
 */

#include <stdio.h>
#include <unistd.h>   /* pipe(), fork(), read(), write(), close() */
#include <sys/wait.h> /* wait() */

int main()
{
    int p[2];
    pipe(p);  /* p[0] = read end, p[1] = write end */

    int pid = fork();  /* duplicate process; pid > 0 in parent, 0 in child */

    if (pid != 0) { /* parent */
        close(p[0]);                              /* close unused read end */
        write(p[1], "hello from parent\n", 18);  /* send message to child */
        close(p[1]);                              /* closing signals EOF to child */
        wait(NULL);                               /* wait for child to terminate */
    }
    else { /* child */
        close(p[1]);                              /* close unused write end */
        char buf[100];
        int readB = read(p[0], buf, sizeof(buf)); /* read until EOF */
        write(1, buf, readB);                     /* print to stdout */
        write(1, "Child Process Terminated\n", 25);
        close(p[0]);
    }

    return 0;
}