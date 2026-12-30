#include "Process_file/process_file.h"
#include "Linked_list/linked_list.h"
#include "interface/interface.h"
#include "BST/BST.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool is_valid_args(int argc);
bool is_valid_pointer(FILE *fptr);
void search_word(Node *root);

int main(int argc, char *argv[])
{
    if (!is_valid_args(argc))
    {
        return 1;
    }

    FILE *fptr;
    fptr = fopen(argv[1], "r");

    if (!is_valid_pointer(fptr))
    {
        return 1;
    }

    Node *root = NULL;
    fill_tree(fptr, &root);
    printf("Index created successfully.\n");

    Choice act;
    while (act != EXIT)
    {
        act = choose_action();

        switch (act)
        {
        case SEARCH:
            search_word(root);
            break;
        case STATS:
            print_stats(root);
            break;
        case EXIT:
            break;
        default:
            break;
        }
    }

    fclose(fptr);
    free_tree(root);

    return 0;
}

void search_word(Node *root)
{

    char *search_word = input_word();

    Node *nodeWord = search(root, search_word);
    if (nodeWord == NULL)
    {
        printf("Word not found\n");
    }
    else
    {
        printf("Found at indexes: ");
        print_indexes(nodeWord->wordList);
    }
    free(search_word);
}

bool is_valid_args(int argc)
{
    if (argc < 2 || argc > 2)
    {
        printf("invalid arguments. try again\n");
        return false;
    }
    return true;
}

bool is_valid_pointer(FILE *fptr)
{
    if (fptr == NULL)
    {
        printf("Failed");
        return false;
    }
    return true;
}
