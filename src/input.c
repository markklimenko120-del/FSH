#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

int getPrompt(void);
int readLine(string *buf, FILE *fp);
off_t scriptSize(int fd);
int openScript(c_string script_name);
FILE * fdopenScript(int fd);

int interactiveMode(string *buf)
{
    getPrompt();
    return readLine(buf, stdin);
}

int nonInteractiveMode(string *buf, string script_name)
{
    FILE *fp = NULL;
    if (script_name) {
        int fd = openScript(script_name);
        if (fd == -1) goto _error;
    
        off_t scr_size = scriptSize(fd);
        if (scr_size == -1) goto _error;
    
        fp = fdopenScript(fd);
        if (fp == NULL) goto _error;
    }
    else fp = stdin;
    
    return readLine(buf, fp); 
    _error:
    free(*buf);
    return -1;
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

int readLine(string *buf, FILE *fp) 
{
    string tmp_buf = NULL;
    ssize_t nread = 0;
    size_t tmp_cap = 0;
    if ((nread = getline((char **)&tmp_buf, &tmp_cap, fp)) == -1) goto _error;
    if ((*buf = malloc(nread + 1)) == NULL) goto _error;
    memcpy(*buf, tmp_buf, (size_t)nread);
    (*buf)[nread] = '\0';
    
    free(tmp_buf);
    return 0;
    _error:
    free(tmp_buf);
    free(*buf);
    return -1;
}

off_t scriptSize(int fd)
{
    struct stat st;
    if (fstat(fd, &st) == -1)
        return -1;

    if (S_ISREG(st.st_mode)) return st.st_size;
    else if (S_ISDIR(st.st_mode)) fprintf(stderr, "error: it's the directory\n");
    else if (S_ISBLK(st.st_mode)) fprintf(stderr, "error: it's the block device\n");
    else if (S_ISCHR(st.st_mode)) fprintf(stderr, "error: it's the char device\n");
    else if (S_ISFIFO(st.st_mode)) fprintf(stderr, "error: it's the fifo\n");
    else if (S_ISSOCK(st.st_mode)) fprintf(stderr, "error: it's the socket\n");
    return -1;
}

int openScript(c_string script_name)
{
    int fd = open((char *)script_name, O_RDONLY);
    if (fd == -1) fprintf(stderr, "error: cannot open script\n");
    return fd;
}

FILE * fdopenScript(int fd)
{
    FILE *fp = fdopen(fd, "r");
    if (fp == NULL) fprintf(stderr, "error: cannot create FILE from fd");
    return fp;
}