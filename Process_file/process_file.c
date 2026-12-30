#include "process_file.h"
#include "../BST/BST.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int index, lines;
size_t max_length;
char *word;

static void update_longest(size_t length, char *token);

/* tokenize the words and insert them into the BST */
void fill_tree(FILE *fptr, Node **root)
{
    char line[100], *token;
    index = 0;
    lines = 0;

    while (fgets(line, sizeof(line), fptr))
    {
        token = strtok(line, " ,.[];:\"?!\n");
        do
        {
            insert(root, token, index);
            index++;

            size_t length = strlen(token);
            if (length > max_length)
            {
                update_longest(length, token);
            }

        } while ((token = strtok(NULL, " ,.[];:\"?!\n")));
        lines++;
    }

}

static void update_longest(size_t length, char *token)
{
    char *temp = realloc(word, length + 1);

    if (temp == NULL)
    {
        perror("realloc");
        exit(EXIT_FAILURE);
    }

    word = temp;
    strcpy(word, token);
    max_length = length;
}


int get_total(void)
{
    return index;
}

int get_lines(){
    return lines;
}

size_t get_max_length(void)
{
    return max_length;
}

const char *get_longest_word(void)
{
    return word;
}

