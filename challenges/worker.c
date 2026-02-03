#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("Worker started\n");

    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    char *val = getenv("MYVAR");
    if (val) {
        printf("MYVAR=%s\n", val);
    } else {
        printf("MYVAR not set\n");
    }

    return 0;
}

