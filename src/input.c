/* 
TODO(markklimenko120-del) implement functions for geting raw input from:
    STDIN (in interactive and not-interactive mode)
    File (only in not-interactive mode)
*/
#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

int getPrompt(void);
int readLine(string *buf);

int 
interactiveMode(string *buf)
{
    getPrompt();
    return readLine(buf);
}

int getPrompt(void)
{
    if (write(2, "$ ", 2) == -1)
    {
        perror("not get prompt: ");
        return -1;
    }
    return 0;
}

int readLine(string *buf) 
{
    string tmp_buf = NULL;
    ssize_t nread = 0;
    size_t tmp_cap = 0;
    if ((nread = getline((char **)&tmp_buf, &tmp_cap, stdin)) == -1) goto _error;
    if ((*buf = malloc(nread + 1)) == NULL) goto _error;
    memcpy(*buf, tmp_buf, (size_t)nread);
    (*buf)[nread] = '\0';
    
    free(tmp_buf);
    return 0;
    _error:
    free(tmp_buf);
    return -1;
}
