#define TEST_STR "Hello, World!"
#define TEST_SCRIPT "test.sh"

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "utils.h"

int main(void)
{
    string script_name = NULL;
    string buffer;
    
    if (script_name != NULL) {
        if (nonInteractiveMode(&buffer, script_name) != -1) {
            printf("%s\n", buffer);
            free(buffer);
        }
    } 
    else if (isatty(STDIN_FILENO) > 0) {
        while (interactiveMode(&buffer) != -1) {
            printf("%s\n", buffer);
            free(buffer);
        }
    }
    return 0;
}