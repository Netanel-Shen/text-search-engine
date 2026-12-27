#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../BST/BST.h"
#include "../Linked_list/linked_list.h"
#include "../Process_file/process_file.h"

/* ================= Linked List Tests ================= */

void test_create_list(void)
{
    ListNode *head = create_list(5);

    assert(head != NULL);
    assert(head->value == 5);
    assert(head->next == NULL);

    free_list(head);
}

void test_append_item(void)
{
    ListNode *head = create_list(5);

    append_item(&head, 10);
    append_item(&head, 15);

    assert(head->value == 5);
    assert(head->next->value == 10);
    assert(head->next->next->value == 15);
    assert(head->next->next->next == NULL);

    free_list(head);
}

void test_append_empty_list(void)
{
    ListNode *head = NULL;

    append_item(&head, 10);

    assert(head != NULL);
    assert(head->value == 10);
    assert(head->next == NULL);

    free_list(head);
}

/* ================= BST Tests ================= */

void test_create_node(void)
{
    Node *node = create_node("hello", 0);

    assert(node != NULL);
    assert(strcmp(node->string, "hello") == 0);
    assert(node->left == NULL);
    assert(node->right == NULL);
    assert(node->wordList != NULL);
    assert(node->wordList->value == 0);

    free_tree(node);
}

void test_tree_insert(void)
{
    Node *root = NULL;

    insert(&root, "hello", 0);
    insert(&root, "apple", 1);
    insert(&root, "world", 2);

    assert(root != NULL);
    assert(strcmp(root->string, "hello") == 0);
    assert(strcmp(root->left->string, "apple") == 0);
    assert(strcmp(root->right->string, "world") == 0);
    assert(tree_size(root) == 3);

    free_tree(root);
}

void test_duplicate_word(void)
{
    Node *root = NULL;

    insert(&root, "hello", 0);
    insert(&root, "hello", 3);
    insert(&root, "hello", 7);

    assert(tree_size(root) == 1);

    ListNode *list = root->wordList;

    assert(list->value == 0);
    assert(list->next->value == 3);
    assert(list->next->next->value == 7);
    assert(list->next->next->next == NULL);

    free_tree(root);
}

void test_search(void)
{
    Node *root = NULL;

    insert(&root, "hello", 0);
    insert(&root, "world", 1);
    insert(&root, "apple", 2);

    assert(search(root, "hello") != NULL);
    assert(search(root, "world") != NULL);
    assert(search(root, "apple") != NULL);
    assert(search(root, "missing") == NULL);

    free_tree(root);
}

void test_empty_tree(void)
{
    Node *root = NULL;

    assert(search(root, "hello") == NULL);
    assert(tree_size(root) == 0);
    assert(tree_height(root) == -1);

    free_tree(root);
}

/* ================= Integration Tests ================= */

void test_file_indexing(void)
{
    FILE *file = tmpfile();

    assert(file != NULL);

    fputs("hello world hello", file);
    rewind(file);

    Node *root = NULL;

    tokenize_words_fill_tree(file, &root);

    assert(tree_size(root) == 2);

    Node *hello = search(root, "hello");

    assert(hello != NULL);
    assert(hello->wordList->value == 0);
    assert(hello->wordList->next->value == 2);
    assert(hello->wordList->next->next == NULL);

    Node *world = search(root, "world");

    assert(world != NULL);
    assert(world->wordList->value == 1);
    assert(world->wordList->next == NULL);

    fclose(file);
    free_tree(root);
}

void test_empty_file(void)
{
    FILE *file = tmpfile();
    assert(file != NULL);

    Node *root = NULL;

    tokenize_words_fill_tree(file, &root);

    assert(root == NULL);

    fclose(file);
    free_tree(root);
}

/* ================= Test Runner ================= */

int main(void)
{
    test_create_list();
    test_append_item();
    test_append_empty_list();

    test_create_node();
    test_tree_insert();
    test_duplicate_word();
    test_search();
    test_empty_tree();

    test_file_indexing();
    test_empty_file();

    printf("All 10 tests passed!\n");

    return 0;
}
