#include "memleak.h"
#include <stdio.h>

int main(void)
{
    /* Intentional memory leak (for testing) */
    char *leak1 = MALLOC(100);

    /* Properly managed memory */
    int *num = MALLOC(sizeof(int));
    if (num != NULL)
    {
        *num = 10;
        FREE(num);
    }

    /* Another intentional memory leak */
    double *leak2 = MALLOC(200 * sizeof(double));

    /* Report memory leaks */
    WriteMemLeak();

    return 0;
}
