/*
 * list.c
 *
 * created on: 2025-02-17
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <stdlib.h>

#include "list.h"

/* incomplete datatype definition */
typedef struct node* node_ptr;

/* node structure */
struct node {
    void        *data;
    struct node *next;
    struct node *prev;
};

/* list structure */
struct list {
    struct node *head;
    struct node *tail;
    struct node *iterate;
};

/* static functions */
static node_ptr merge_sort(node_ptr head, compare_function fn_compare);
static node_ptr merge(node_ptr left, node_ptr right, compare_function fn_compare);
static node_ptr find_middle_node(node_ptr node);

/* static node functions */
static node_ptr create_node(void *data);
static void free_node(node_ptr node);


list_ptr
create_list()
{
    list_ptr list = calloc(1, sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    list->head    = NULL;
    list->tail    = NULL;
    list->iterate = NULL;
    return list;
}

void
free_list(list_ptr list, free_function fn_free)
{
    node_ptr current, next;
    if (list == NULL) {
        return;
    }
    current = list->head;
    while (current != NULL) {
        if (fn_free != NULL) {
            fn_free(current->data);
        }
        next = current->next;
        free_node(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->iterate = NULL;
    free(list);
}

void*
add_into_list(list_ptr list, void *data)
{
    node_ptr node;
    if (list == NULL || data == NULL) {
        return NULL;
    }
    node = create_node(data);
    if (node == NULL) {
        return NULL;
    }
    if (list->tail == NULL) {
        list->tail = node;
        list->head = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }
    return node->data;
}

void*
add_sorted_into_list(list_ptr list, void *data, compare_function fn_compare)
{
    node_ptr node, current;
    if (list == NULL || data == NULL || fn_compare == NULL) {
        return NULL;
    }
    node = create_node(data);
    if (node == NULL) {
        return NULL;
    }
    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
        return node->data;
    }
    current = list->head;
    while (current != NULL) {
        if (fn_compare(current->data, data) > 0) {
            if (current->prev == NULL) {
                list->head = node;
            } else {
                node->prev = current->prev;
                current->prev->next = node;
            }
            current->prev = node;
            node->next = current;
            break;
        }
        current = current->next;
    }
    if (current == NULL) {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }
    return node->data;
}

int
remove_from_list(list_ptr list, void *value, compare_function fn_compare, free_function fn_free)
{
    node_ptr current;
    if (list == NULL || value == NULL || fn_compare == NULL) {
        return -1;
    }
    if (list->head == NULL) {
        return 1;
    }
    list->iterate = NULL;
    current = list->head;
    while (current != NULL) {
        if (fn_compare(current->data, value) == 0) {
            if (current->prev == NULL && current->next == NULL) {
                list->head = NULL;
                list->tail = NULL;
            } else if (current->prev == NULL) {
                list->head = current->next;
                current->next->prev = NULL;
            } else if (current->next == NULL) {
                list->tail = current->prev;
                current->prev->next = NULL;
            } else {
                current->next->prev = current->prev;
                current->prev->next = current->next;
            }
            if (fn_free != NULL) {
                fn_free(current->data);
            }
            free_node(current);
            return 0;
        }
        current = current->next;
    }
    return 1;
}

int
count_list(list_ptr list)
{
    int count = 0;
    node_ptr current;
    if (list == NULL) {
        return 0;
    }
    current = list->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void*
search_list(list_ptr list, void *value, compare_function fn_compare)
{
    node_ptr current;
    if (list == NULL || value == NULL || fn_compare == NULL) {
        return NULL;
    }
    current = list->head;
    while (current != NULL) {
        if (fn_compare(current->data, value) == 0) {
            return current->data;
        }
        current = current->next;
    }
    return NULL;
}

void
sort_list(list_ptr list, compare_function fn_compare)
{
    if (list == NULL || fn_compare == NULL) {
        return;
    }
    if (list->head == NULL) {
        return;
    }
    list->head = merge_sort(list->head, fn_compare);
    list->tail = list->head;
    while (list->tail->next != NULL) {
        list->tail = list->tail->next;
    }
}

static node_ptr
merge_sort(node_ptr head, compare_function fn_compare)
{
    node_ptr left, right, middle, half;
    if (head == NULL || head->next == NULL) {
        return head;
    }
    middle = find_middle_node(head);
    half = middle->next;
    middle->next = NULL;
    half->prev = NULL;
    left = merge_sort(head, fn_compare);
    right = merge_sort(half, fn_compare);
    return merge(left, right, fn_compare);
}

static node_ptr
merge(node_ptr left, node_ptr right, compare_function fn_compare)
{
    node_ptr head, current;
    if (left == NULL) {
        return right;
    }
    if (right == NULL) {
        return left;
    }
    head = NULL;
    current = NULL;
    while (left != NULL && right != NULL) {
        if (fn_compare(left->data, right->data) > 0) {
            if (head == NULL) {
                head = right;
                current = head;
            } else {
                right->prev = current;
                current->next = right;
                current = current->next;
            }
            right = right->next;
        } else {
            if (head == NULL) {
                head = left;
                current = head;
            } else {
                left->prev = current;
                current->next = left;
                current = current->next;
            }
            left = left->next;
        }
    }
    if (left != NULL) {
        current->next = left;
        left->prev = current;
    } else {
        current->next = right;
        right->prev = current;
    }
    return head;
}

static node_ptr
find_middle_node(node_ptr node)
{
    node_ptr slow, fast;
    if (node == NULL || node->next == NULL) {
        return node;
    }
    slow = node;
    fast = node->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

void
iterate_list_set_head(list_ptr list)
{
    if (list == NULL) {
        return;
    }
    list->iterate = list->head;
}

void
iterate_list_set_tail(list_ptr list)
{
    if (list == NULL) {
        return;
    }
    list->iterate = list->tail;
}

void*
iterate_list_next(list_ptr list)
{
    void *data;
    if (list == NULL) {
        return NULL;
    }
    if (list->iterate == NULL) {
        return NULL;
    }
    data = list->iterate->data;
    list->iterate = list->iterate->next;
    return data;
}

void*
iterate_list_prev(list_ptr list)
{
    void *data;
    if (list == NULL) {
        return NULL;
    }
    if (list->iterate == NULL) {
        return NULL;
    }
    data = list->iterate->data;
    list->iterate = list->iterate->prev;
    return data;
}

int
iterate_list_delete(list_ptr list, free_function fn_free)
{
    void *data;
    node_ptr current;
    if (list == NULL) {
        return -2;
    }
    if (list->iterate == NULL) {
        return -1;
    }
    current = list->iterate;
    list->iterate = list->iterate->next;
    if (current->prev == NULL && current->next == NULL) {
        list->head = NULL;
        list->tail = NULL;
    } else if (current->prev == NULL) {
        list->head = current->next;
        current->next->prev = NULL;
    } else if (current->next == NULL) {
        list->tail = current->prev;
        current->prev->next = NULL;
    } else {
        current->next->prev = current->prev;
        current->prev->next = current->next;
    }
    if (fn_free != NULL) {
        fn_free(current->data);
    }
    free_node(current);
    return 0;
}

static node_ptr
create_node(void *data)
{
    node_ptr node;
    if (data == NULL) {
        return NULL;
    }
    node = calloc(1, sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

static void
free_node(node_ptr node)
{
    if (node == NULL) {
        return;
    }
    node->data = NULL;
    node->next = NULL;
    node->prev = NULL;
    free(node);
}
