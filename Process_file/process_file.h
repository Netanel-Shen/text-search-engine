#ifndef READ_FILE_H
#define READ_FILE_H
#include "../BST/BST.h"
#include <stdio.h>

void count_words(FILE *fptr);
void fill_tree(FILE *fptr,Node **root);
int get_total(void);
int get_lines(void);
size_t get_max_length(void);
const char *get_longest_word(void);

#endif
