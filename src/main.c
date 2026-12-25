#define TEST_STR "Hello, World!"

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "utils.h"

int main(void)
{
    string buffer;
    while (1) {
        if (interactiveMode(&buffer) != -1) {
            printf("%s\n", buffer);
            free(buffer);
        }
    }
    return 0;
}