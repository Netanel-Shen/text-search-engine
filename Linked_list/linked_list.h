#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct ListNode
{
    int value;
    struct ListNode *next;

} ListNode;

ListNode *create_list(int value);

void append_item(ListNode **head, int value);
void delete_item(ListNode **head, int value);
void insert_item(ListNode **head, int value);


void print_list(ListNode *ListNode);
void print_indexes(ListNode *first);
void free_list(ListNode *head);




#endif
