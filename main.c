#include "Process_file/process_file.h"
#include "Linked_list/linked_list.h"
#include "BST/BST.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 2)
    {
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
    tokenize_words_fill_tree(fptr, &root);
    printf("Index created successfully.\n");

    char word[20] = "";

    while (1)
    {
        printf("Enter a word: ");

        fgets(word, 20, stdin);
        word[strcspn(word, "\n")] = '\0';

        if (strcmp(word, "exit") == 0)
        {
            break;
        }

        Node *nodeWord = search(root, word);
        if (nodeWord == NULL)
        {
            printf("Word not found\n");
            continue;
        }
        printf("Found at indexes: ");
        print_indexes(nodeWord->wordList);
    }


    rewind(fptr);

    fclose(fptr);
    free_tree(root);

    return 0;
}
