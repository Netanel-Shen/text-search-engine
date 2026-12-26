#ifndef READ_FILE_H
#define READ_FILE_H
#include <stdio.h>

int count_words(FILE *fptr);
char **token_words(FILE *fptr,char **arr);

#endif
