/*
 * arraylist.c
 *
 * created on: 2025-12-18
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "arraylist.h"

#define ALLOC_SIZE 1024

struct array_list {
    void **array;
    int32_t count;
    int32_t size;
};


a_list_ptr
create_arraylist()
{
    a_list_ptr a_list = calloc(1, sizeof(*a_list));
    if (a_list == NULL) {
        return NULL;
    }
    a_list->array = NULL;
    a_list->count = 0;
    a_list->size = 0;
    return a_list;
}

void
free_arraylist(a_list_ptr a_list, free_function fn_free)
{
    if (a_list == NULL) {
        return;
    }
    if (fn_free != NULL) {
        for (int index = 0; index < a_list->count; index++) {
            fn_free(a_list->array[index]);
            a_list->array[index] = NULL;
        }
    }
    free(a_list->array);
    a_list->array = NULL;
    a_list->count = 0;
    a_list->size = 0;
    free(a_list);
}

void*
add_into_arraylist(a_list_ptr a_list, void *data)
{
    void *new_location;
    if (a_list == NULL || data == NULL) {
        return NULL;
    }
    if (a_list->count % ALLOC_SIZE == 0) {
        new_location = realloc(a_list->array, (a_list->size + ALLOC_SIZE) * sizeof(void *));
        if (new_location == NULL) {
            return NULL;
        }
        a_list->array = new_location;
        a_list->size += ALLOC_SIZE;
    }
    a_list->array[a_list->count] = data;
    a_list->count++;
    return a_list->array[a_list->count - 1];
}

void*
get_data_from_arraylist(a_list_ptr a_list, int32_t index)
{
    if (a_list == NULL || index < 0 || index >= a_list->count) {
        return NULL;
    }
    return a_list->array[index];
}

void*
search_arraylist(a_list_ptr a_list, void *value, compare_function fn_compare)
{
    if (a_list == NULL || value == NULL || fn_compare == NULL) {
        return NULL;
    }
    for (int index = 0; index < a_list->count; index++) {
        if (fn_compare(a_list->array[index], value) == 0) {
            return a_list->array[index];
        }
    }
    return NULL;
}

void
sort_arraylist(a_list_ptr a_list, compare_function fn_compare)
{
    if (a_list == NULL || fn_compare == NULL) {
        return;
    }
    qsort(a_list->array, a_list->count, sizeof(void *), fn_compare);
}

int32_t
count_arraylist(a_list_ptr a_list)
{
    if (a_list == NULL) {
        return 0;
    }
    return a_list->count;
}
