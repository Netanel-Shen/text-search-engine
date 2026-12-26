#ifndef BST_H
#define BST_H
#include "../Linked_list/linked_list.h"

typedef struct Node
{
    char *string;
    struct Node *left;
    struct Node *right;
    ListNode *wordList;

} Node;

Node *create_node(const char* string,int index);
void insert(Node **root,const char* string,int index);
void delete_node(Node **root,const char* string);

Node *search(Node *root,const char* string);
void print_inorder(Node *root);

Node *find_min(Node *root);
Node *find_max(Node *root);

int tree_size(Node *root);
int tree_sum(Node *root);
int tree_height(Node *root);
int count_leaves(Node *root);

void free_tree(Node *root);


#endif
