#include "Process_file/process_file.h"
#include "Linked_list/linked_list.h"
#include "BST/BST.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    FILE *fptr;
    fptr = fopen(argv[1], "r");

    int word_count = 0;
    char **arr;


    if (fptr == NULL)
    {
        printf("The file failed to open.");
        return 0;
    }
    else if (argc < 2 || argc > 2) {
        printf("invalid arguments. try again\n");
        return 1;
    }
    
    Node *root = create_node("hello");
    insert(&root,"hey");
    insert(&root,"all");
    print_inorder(root);


    word_count = count_words(fptr);
    arr = malloc((sizeof(*arr) * (size_t) word_count));

    rewind(fptr);

    arr = token_words(fptr,arr);
    for (int i = 0; i < word_count; i++) {
        printf("%s ",arr[i]);
    }

    fclose(fptr);


    return 0;
}
