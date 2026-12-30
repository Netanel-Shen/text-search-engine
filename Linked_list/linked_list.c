#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

ListNode *create_list(int value)
{
    ListNode *head = malloc(sizeof(*head));
    if (head == NULL)
    {
        return NULL;
    }
    head->value = value;
    head->next = NULL;
    return head;
}

/* appends new node to the end of the list */
void append_item(ListNode **head, int value)
{
    if (*head == NULL)
    {
        ListNode *node = malloc(sizeof(ListNode));
        if (node == NULL)
        {
            return;
        }
        *head = node;
        (*head)->value = value;
        (*head)->next = NULL;
        return;
    }

    ListNode *curr = *head;
    while (curr->next != NULL)
    {
        curr = curr->next;
    }

    ListNode *node = malloc(sizeof(ListNode));
    node->value = value;
    curr->next = node;

    node->next = NULL;
}

/* insert a new node to the list by value */
void insert_item(ListNode **head, int value)
{

    if ((*head) == NULL)
    {
        ListNode *node = malloc(sizeof(ListNode));
        *head = node;
        (*head)->value = value;
        (*head)->next = NULL;
        return;
    }

    ListNode *curr = *head;
    ListNode *node = malloc(sizeof(ListNode));
    node->value = value;

    // handle case where node should become new head
    if ((*head)->value > value)
    {
        node->next = *head; // next points to current head
        *head = node;       // head now points to the new node
        return;
    }

    while (curr->next != NULL)
    {
        if ((curr->next)->value > value)
        {
            break;
        }
        curr = curr->next;
    }

    ListNode *temp = curr->next;

    curr->next = node;
    node->next = temp;
}

/* deletes a node by value */
void delete_item(ListNode **head, int value)
{
    if (*head == NULL)
    {
        return;
    }

    // handle case first node is to be deleted
    if ((*head)->value == value)
    {
        ListNode *delete = *head;
        (*head) = (*head)->next;
        free(delete);
        return;
    }

    ListNode *curr = *head;
    while (curr->next != NULL && curr->next->value != value)
    {
        curr = curr->next;
    }
    if (curr->next == NULL)
    {
        return;
    }

    ListNode *temp = curr->next->next;
    free(curr->next);
    curr->next = temp;
}

void print_list(ListNode *first)
{
    if (first == NULL)
    {
        printf("Empty list");
        return;
    }
    int index = 1;
    ListNode *curr = first;

    while (1)
    {
        printf("node: %d, value: %d\n", index++, curr->value);
        if (curr->next == NULL)
        {
            break;
        }
        curr = curr->next;
    }
    printf("--------------------------\n");
}

void print_indexes(ListNode *first)
{
    if (first == NULL)
    {
        printf("Empty list");
        return;
    }
    ListNode *curr = first;

    while (1)
    {
        printf("%d", curr->value);
        if (curr->next == NULL)
        {
            break;
        }
        printf(", ");
        curr = curr->next;
    }
    printf("\n");
}

void free_list(ListNode *head)
{
    if (head == NULL)
    {
        return;
    }

    ListNode *curr = head;

    while (1)
    {

        ListNode *temp = curr->next;

        free(curr);
        if (temp == NULL)
        {
            break;
        }

        curr = temp;
    }
}
