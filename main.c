#include "Process_file/process_file.h"
#include "Linked_list/linked_list.h"
#include "BST/BST.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 2) {
        printf("invalid arguments. try again\n");
        return 1;
    }

    FILE *fptr;
    fptr = fopen(argv[1], "r");

    if (fptr == NULL)
    {
        printf("Failed");
        return 0;
    }
    
    Node *root = NULL;
    tokenize_words_fill_tree(fptr,&root);
    
    print_inorder(root);

    rewind(fptr);

    fclose(fptr);
    free_tree(root);


    return 0;
}
