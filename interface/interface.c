#include "interface.h"
#include "../Process_file/process_file.h"
#include "../BST/BST.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void print_dash(void){
    printf("----------------------------------------------------------------------------\n");
}

char *input_word(void)
{
    char *search_word = malloc(sizeof(*search_word) * 20);
    printf("Enter a word: ");

    fgets(search_word, 20, stdin);
    search_word[strcspn(search_word, "\n")] = '\0';

    return search_word;
}

void print_stats(Node *root)
{
    Node *longest = search(root, get_longest_word());
    print_dash();
    printf("STATISTICS\n\n");

    printf("%-15s %-15s %-25s %-10s %-10s\n",
           "Total words", "Total lines", "Longest word", "Length", "Index");

    printf("%-15d %-15d %-25s %-12zu",
           get_total() - 1,
           get_lines(),
           get_longest_word(),
           get_max_length());

    print_indexes(longest->wordList);

    print_dash();
}

Choice choose_action(void)
{

    printf("[1] Search word\n[2] Show stats\n[3] Exit\nYour choice: ");

    char buffer[4];

    fgets(buffer, sizeof(buffer), stdin);

    int action = atoi(buffer);

    switch (action)
    {
    case 1:
        return SEARCH;
    case 2:
        return STATS;
    case 3:
        return EXIT;
    default:
        return EXIT;
    }
}
