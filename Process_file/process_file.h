#ifndef READ_FILE_H
#define READ_FILE_H
#include "../BST/BST.h"
#include <stdio.h>

int count_words(FILE *fptr);
void tokenize_words_fill_tree(FILE *fptr,Node **root);

#endif
