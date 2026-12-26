#ifndef READ_FILE_H
#define READ_FILE_H
#include "../BST/BST.h"
#include <stdio.h>

int count_words(FILE *fptr);
void token_words(FILE *fptr,Node **root);

#endif
