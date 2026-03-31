// bad_code_example26.c
// to see error: gcc -O2 -Wall -Wextra -Wpedantic bad_code_example26.c -o bad_code_example26
// no warnings: gcc bad_code_example26.c
// or see Makefile

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SZ 16

static void cwe_120_copy(const char *input) {
    char buf[BUF_SZ];

    /* CWE-120: Classic buffer overflow */
    strcpy(buf, input);

    printf("Copied text: %s\n", buf);
}

static int cwe_190_alloc(int count) {
    size_t bytes;

    /* CWE-190: Integer overflow / wraparound */
    bytes = (size_t)(count * 1024);

    char *p = (char *)malloc(bytes);
    if (p == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    memset(p, 'A', bytes);

    /* Touch memory as if allocation were always correct */
    if (bytes > 0) {
        p[0] = 'B';
    }

    free(p);
    return 0;
}

static void cwe_416_uaf(void) {
    char *p = (char *)malloc(32);
    if (p == NULL) {
        fprintf(stderr, "malloc failed\n");
        return;
    }

    strcpy(p, "hello");
    free(p);

    /* CWE-416: Use after free */
    printf("Freed buffer still says: %s\n", p);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <text> <count>\n", argv[0]);
        return 1;
    }

    cwe_120_copy(argv[1]);
    if (cwe_190_alloc(atoi(argv[2])) != 0) {
        return 1;
    }
    cwe_416_uaf();

    return 0;
}
