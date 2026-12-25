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
int readLine(string *buf, size_t *cap, size_t *len, FILE *fp);

int 
interactiveMode(string *buf)
{
    size_t cap = 0;
    size_t len = 0;
    getPrompt();
    return readLine(buf, &cap, &len, stdin);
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

int readLine(string *buf, size_t *cap, size_t *len, FILE *fp)
{
    string tmp = NULL;
    size_t tmp_cap = 0;
    ssize_t nread = 0;
    
    nread = getline((char **)&tmp, &tmp_cap, fp);
    if (nread == -1) goto _error;
    
    size_t need = *len + (size_t)nread + 1;
    if (need > *cap) {
        size_t new_cap = *cap ? *cap : 128;
        while (new_cap < need)
            new_cap *= 2;
        string p = realloc(*buf, new_cap);
        if (!p) goto _error;
        *buf = p;
        *cap = new_cap;
    }
    
    memcpy(*buf + *len, tmp, (size_t)nread);
    *len += (size_t)nread;
    (*buf)[*len] = '\0';
    
    free(tmp);
    return 0;
    _error:
    free(tmp);
    return -1;
}

