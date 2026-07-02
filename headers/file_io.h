

#include <stdio.h>

#ifndef FILE_IO_H
#define FILE_IO_H


FILE* open_file(const char *filename, const char *mode);
void close_file(FILE *fp);
int read_line(FILE *fp, char *buffer);

#endif