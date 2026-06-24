#include "edoslib.h"

int main(void)
{
    int t;

    printf("EDOS init process: pid=%d!\n", getpid());

    t = time();
    printf("Time after boot: %d ticks\n", t);

    console_puts("Init going to sleep for 4 ticks...\n");
    sleep(4);

    t = time();
    printf("Time after sleep: %d ticks\n", t);

    console_puts("init awake! Finishing...\n");
    return 0;
}
