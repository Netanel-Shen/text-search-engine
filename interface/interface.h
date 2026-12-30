#ifndef INTERFACE_H
#define INTERFACE_H
#include "../BST/BST.h"

typedef enum
{
    SEARCH,
    STATS,
    EXIT
} Choice;

char *input_word(void);
void print_stats(Node *root);
Choice choose_action(void);

#endif
