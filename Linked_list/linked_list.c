#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define DEBUG1 // compile only this file. not main.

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

    if ((*head) == NULL) {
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
    if (first == NULL) {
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

        printf("freed a node\n");
        free(curr);
        if (temp == NULL)
        {
            break;
        }

        curr = temp;
    }
}

#if defined(DEBUG)
/* Checks the exact contents and length of a list */
static void assert_list(Node *head, const int values[], int size)
{
    Node *curr = head;

    for (int i = 0; i < size; i++)
    {
        assert(curr != NULL);
        assert(curr->value == values[i]);
        curr = curr->next;
    }

    assert(curr == NULL);
}

int main(void)
{
    /*#########################################*/
    // TEST 1: CREATE LIST
    /*#########################################*/

    ListNode *head1 = create_list(10);

    assert(head1 != NULL);
    assert(head1->value == 10);
    assert(head1->next == NULL);

    free_list(head1);
    head1 = NULL;

    printf("All create_list tests passed!\n");

    /*#########################################*/
    // TEST 2: APPEND
    /*#########################################*/

    ListNode *head2 = NULL;

    // Append to an empty list
    append_item(&head2, 10);

    assert(head2 != NULL);
    assert(head2->value == 10);
    assert(head2->next == NULL);

    // Append multiple nodes
    append_item(&head2, 20);
    append_item(&head2, 30);

    int expected2[] = {10, 20, 30};

    assert_list(head2, expected2, 3);

    // Append duplicate value
    append_item(&head2, 30);

    int expected2b[] = {10, 20, 30, 30};

    assert_list(head2, expected2b, 4);

    // Append a smaller value
    // Append should preserve insertion order
    append_item(&head2, 5);

    int expected2c[] = {10, 20, 30, 30, 5};

    assert_list(head2, expected2c, 5);

    free_list(head2);
    head2 = NULL;

    printf("All append_item tests passed!\n");

    /*#########################################*/
    // TEST 3: SORTED INSERTION
    /*#########################################*/

    ListNode *head3 = NULL;

    // Insert into an empty list
    insert_item(&head3, 30);

    int expected3a[] = {30};

    assert_list(head3, expected3a, 1);

    // Insert before head
    insert_item(&head3, 10);

    int expected3b[] = {10, 30};

    assert_list(head3, expected3b, 2);

    // Insert in the middle
    insert_item(&head3, 20);

    int expected3c[] = {10, 20, 30};

    assert_list(head3, expected3c, 3);

    // Insert at the end
    insert_item(&head3, 40);

    int expected3d[] = {10, 20, 30, 40};

    assert_list(head3, expected3d, 4);

    // Insert duplicate
    insert_item(&head3, 20);

    int expected3e[] = {10, 20, 20, 30, 40};

    assert_list(head3, expected3e, 5);

    // Insert negative number and zero
    insert_item(&head3, -10);
    insert_item(&head3, 0);

    int expected3f[] = {-10, 0, 10, 20, 20, 30, 40};

    assert_list(head3, expected3f, 7);

    free_list(head3);
    head3 = NULL;

    printf("All insert_item tests passed!\n");

    /*#########################################*/
    // TEST 4: DELETION
    /*#########################################*/

    ListNode *head4 = NULL;

    // Delete from an empty list
    delete_item(&head4, 10);

    assert(head4 == NULL);

    append_item(&head4, 10);
    append_item(&head4, 20);
    append_item(&head4, 30);
    append_item(&head4, 40);

    // Delete first node
    delete_item(&head4, 10);

    int expected4a[] = {20, 30, 40};

    assert_list(head4, expected4a, 3);

    // Delete middle node
    delete_item(&head4, 30);

    int expected4b[] = {20, 40};

    assert_list(head4, expected4b, 2);

    // Delete last node
    delete_item(&head4, 40);

    int expected4c[] = {20};

    assert_list(head4, expected4c, 1);

    // Delete nonexistent value
    delete_item(&head4, 999);

    assert_list(head4, expected4c, 1);

    // Delete the only remaining node
    delete_item(&head4, 20);

    assert(head4 == NULL);

    // Delete from empty list again
    delete_item(&head4, 20);

    assert(head4 == NULL);

    printf("All basic deletion tests passed!\n");

    /*#########################################*/
    // TEST 5: DELETE DUPLICATE VALUES
    /*#########################################*/

    ListNode *head5 = NULL;

    append_item(&head5, 10);
    append_item(&head5, 20);
    append_item(&head5, 20);
    append_item(&head5, 30);

    // Delete only the first occurrence
    delete_item(&head5, 20);

    int expected5a[] = {10, 20, 30};

    assert_list(head5, expected5a, 3);

    // Delete the remaining occurrence
    delete_item(&head5, 20);

    int expected5b[] = {10, 30};

    assert_list(head5, expected5b, 2);

    // Delete the same value again
    delete_item(&head5, 20);

    assert_list(head5, expected5b, 2);

    free_list(head5);
    head5 = NULL;

    // Delete a duplicate from the head
    head5 = create_list(10);
    append_item(&head5, 10);
    append_item(&head5, 20);

    delete_item(&head5, 10);

    int expected5c[] = {10, 20};

    assert_list(head5, expected5c, 2);

    free_list(head5);
    head5 = NULL;

    printf("All duplicate deletion tests passed!\n");

    /*#########################################*/
    // TEST 6: MIXED OPERATIONS
    /*#########################################*/

    ListNode *head6 = NULL;

    append_item(&head6, 10);
    append_item(&head6, 30);

    insert_item(&head6, 20);
    insert_item(&head6, 5);
    insert_item(&head6, 40);

    delete_item(&head6, 20);
    delete_item(&head6, 5);

    append_item(&head6, 50);

    int expected6[] = {10, 30, 40, 50};

    assert_list(head6, expected6, 4);

    free_list(head6);
    head6 = NULL;

    printf("All mixed operation tests passed!\n");

    /*#########################################*/
    // TEST 7: PRINT LIST
    /*#########################################*/

    ListNode *head7 = NULL;

    // Print empty list (should not crash)
    print_list(head7);

    append_item(&head7, 10);
    append_item(&head7, 20);
    append_item(&head7, 30);

    printf("Expected values: 10, 20, 30\n");

    print_list(head7);

    // Printing should not modify the list
    int expected7[] = {10, 20, 30};

    assert_list(head7, expected7, 3);

    free_list(head7);
    head7 = NULL;

    printf("All print_list tests completed!\n");

    /*#########################################*/
    // TEST 8: FREE LIST
    /*#########################################*/

    // Free an empty list
    free_list(NULL);

    // Free a single node
    ListNode *head8 = create_list(10);

    assert(head8 != NULL);

    free_list(head8);
    head8 = NULL;

    // Free a large list
    for (int i = 0; i < 1000; i++)
    {
        append_item(&head8, i);
    }

    free_list(head8);
    head8 = NULL;

    printf("All free_list tests completed!\n");

    /*#########################################*/

    printf("\n================================\n");
    printf("ALL LINKED LIST TESTS PASSED!\n");
    printf("================================\n");

    return 0;
}

#endif // DEBUG
