#include "process_file.h"
#include "../BST/BST.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int count_words(FILE *fptr)
{
    int word_count = 0;
    int flag = 0;
    int done = 0;
    char ch;

    while ((ch = (char) getc(fptr)) != EOF)
    {
        // if we read a letter or '`' reset flag and done
        if ((ch >= 65 && ch <= 90) || (ch >= 96 && ch <= 122) || ch == 39)
        {
            flag = 0;
            done = 0;
        }
        else
        {
            flag = 1;
        }
        // if we didnt read a letter we finished the first word, increase word count and set done.
        if (flag && !done)
        {
            word_count++;
            done = 1;
        }
    }

    // printf("words: %d\n", words);
    return word_count;
}

// char **token_words(FILE *fptr,char **arr)
// {
//     char line[50], *token;
//     int i = 0,lines = 0;

//     while (fgets(line, sizeof(line), fptr))
//     {
//         token = strtok(line, " ,.[];:?!\n");

//         do
//         {
//             // printf("%s\n", token);
//             arr[i] = malloc(strlen(token) + 1);
//             strcpy(arr[i],token);
//             i++;

//         } while ((token = strtok(NULL, " ,.[];:?!\n")));
//         lines++;
//     }

//     return arr;
// }


/* tokenize the words and insert them into the BST */
void tokenize_words_fill_tree(FILE *fptr,Node **root)
{
    char line[100], *token;
    int index = 0,lines = 0;

    while (fgets(line, sizeof(line), fptr))
    {
        token = strtok(line, " ,.[];:?!\n");
        do
        {
            // printf("%s\n", token);
            insert(root,token,index);
            index++;

        } while ((token = strtok(NULL, " ,.[];:?!\n")));
        lines++;
    }

}
