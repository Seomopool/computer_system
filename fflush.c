/* 
 * fflush.c
 *
 * printf() buffers output internally before writing to stdout.
 * When stdout is redirected to a file (not a terminal),
 * the buffer is flushed only when full or at program exit —
 * meaning intermediate output may not appear until the end.
 * fflush(stdout) forces the buffer to be written immediately.
 */

#include <stdio.h>
#include <unistd.h>  // sleep()

int main()
{
    printf("Step 1\n");
    fflush(stdout);  // 강제로 버퍼 비우기 → 파일에 즉시 씀
    sleep(3);
    printf("Step 2\n");
    return 0;
}