#include "BST.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>


Node *create_node(const char *string,int index)
{
    // creating a node
    Node *node = malloc(sizeof(*node));

    // if memory allocation failed return null, we must return null because the function returns a pointer
    if (node == NULL)
    {
        return NULL;
    }

    // assign the data to node's data, assign NULL to left and right
    node->string = malloc(sizeof(char) * strlen(string) + 1);
    if (node->string == NULL) {
        free(node);
        return NULL;
    }
    strcpy(node->string,string);
    node->left = NULL;
    node->right = NULL;
    node->wordList = create_list(index);
    node->wordList->next = NULL;

    return node;
}

void insert(Node **root,const char *string,int index)
{
    // check if root is null, ie tree is empty, the new node become the root
    if (*root == NULL)
    {
        *root = create_node(string,index);
        return;
    }

    if (strcmp(string, (*root)->string) < 0)
    {
        insert(&((*root)->left), string,index);
    }
    else if (strcmp(string,(*root)->string) > 0)
    {
        insert(&((*root)->right), string,index);
    }
    else if (strcmp(string,(*root)->string) == 0) {
        append_item(&((*root)->wordList),index);
    }
    
    

}

Node *search(Node *root,const char *string)
{

    if (root == NULL)
    {
        return NULL;
    }

    else if (strcmp(root->string,string) == 0)
    {
        return root;
    }

    if (strcmp(string, root->string) < 0)
    {
        return search(root->left, string);
    }
    else
    {
        return search(root->right, string);
    }
}

void print_inorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    print_inorder(root->left);
    printf("%s\n", root->string);
    print_list(root->wordList);
    print_inorder(root->right);
}

void free_tree(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root->string);
    free_list(root->wordList);

    free(root);
}

Node *find_min(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (root->left == NULL)
    {
        return root;
    }
    return find_min(root->left);
}

Node *find_max(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (root->right == NULL)
    {
        return root;
    }
    return find_max(root->right);
}

int tree_size(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    if (root->left == NULL && root->right == NULL)
    {
        return 1;
    }
    // return the left node + right node + 1, + 1 because we need to count the current node.
    return 1 + tree_size(root->left) + tree_size(root->right);
}

// int tree_sum(Node *root)
// {
//     if (root == NULL)
//     {
//         return 0;
//     }

//     return root->data + tree_sum(root->left) + tree_sum(root->right);
// }

int count_leaves(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    if (root->left == NULL && root->right == NULL)
    {
        return 1;
    }
    return count_leaves(root->left) + count_leaves(root->right);
}

int tree_height(Node *root)
{
    if (root == NULL)
    {
        return -1;
    }
    int left = 1 + tree_height(root->left);
    int right = 1 + tree_height(root->right);

    return left > right ? left : right;
}

void delete_node(Node **root,const char *string)
{
    if ((*root) == NULL)
    {
        return;
    }

    bool left = ((*root)->left != NULL);
    bool right = ((*root)->right != NULL);

    // delete node with no children (leaf)
    if ((*root)->string == string && !left && !right)
    {
        free_list((*root)->wordList);
        free(*root);
        *root = NULL;
        return;
    }

    // delete node with only one child
    else if ((*root)->string == string && (left != right))
    {
        Node *next;

        if ((*root)->left != NULL)
        {
            next = (*root)->left;
        }
        else
        {
            next = (*root)->right;
        }
        free_list((*root)->wordList);
        free(*root);
        *root = next;
        return;
    }

    // delete node with two children
    else if ((*root)->string == string)
    {
        Node *to_delete = find_min((*root)->right);
        (*root)->string = to_delete->string;
        delete_node(&((*root)->right), (*root)->string);
        return;
    }

    if (strcmp(string, (*root)->string) < 0)
    { //
        // get the address of the pointer that points to the left child. &( (*root)->left )
        delete_node(&((*root)->left), string);
    }
    else
    {
        delete_node(&((*root)->right), string);
    }
}
