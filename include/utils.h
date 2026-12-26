#ifndef UTILS_H
#define UTILS_H
typedef unsigned char *string;
typedef unsigned const char *c_string;
void * sh_malloc(size_t size);
void * sh_realloc(void *old_p, size_t size);
int sh_isspace(const unsigned char c);
#endif