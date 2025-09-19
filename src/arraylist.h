/*
 * arraylist.h
 *
 * created on: 2025-02-18
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <stdint.h>

/* incomplete datatype definition */
typedef struct array_list* a_list_ptr;

/* function pointers definition */
typedef int (*compare_function)(const void *data, const void *value);
typedef void (*free_function)(void *data);


/*
 * to create an instance of array_list (pointer to array_list structure)
 *
 * success: a valid non-nullable pointer
 * failure: returns NULL
 */
a_list_ptr create_arraylist();

/*
 * to free the instance of the array_list and all the data elements pointed by the array_list
 * 1. a_list - instance of the array_list structure
 * 2. fn_free - function to free each data. if NULL, it will ignore the data
 */
void free_arraylist(a_list_ptr a_list, free_function fn_free);

/*
 * to add the element (ie., data_pointer) to the end of the array_list
 * 1. a_list - instance of the array_list structure
 * 2. data - pointer to the data to be stored in the array_list
 *
 * success: void *data (the same data_pointer you sent to store)
 * failure: returns NULL
 */
void* add_into_arraylist(a_list_ptr a_list, void *data);

/*
 * to get the data_element_pointer from the array_list based on its index position
 * 1. a_list - instance of the array_list structure
 * 2. index - index of the data_pointer (or element)
 *
 * success: returns the data_pointer present in the index
 * failure: returns NULL
 */
void* get_data_from_arraylist(a_list_ptr a_list, int32_t index);

/*
 * to search data based on the value (or data)
 * 1. a_list - instance of the array_list structure
 * 2. value - pointer to the value (or data) to compare with each data_pointer in the array_list
 * 3. fn_compare - function pointer to compare a data_pointer with a value_pointer
 *
 * success: returns data_pointer that matches the comparison result
 * failure: returns NULL (in case of error, or not found)
 */
void* search_arraylist(a_list_ptr a_list, void *value, compare_function fn_compare);

/*
 * to sort the array_list content
 * 1. a_list - instance of the array_list structure
 * 2. fn_compare - a function pointer to compare two data_pointer
 */
void sort_arraylist(a_list_ptr a_list, compare_function fn_compare);

/*
 * to get the number of elements present in (pointed by) the array_list
 * 1.  a_list - instance of the array_list structure
 *
 * success: returns the number of elements, (i.e., >= 0)
 * failure: returns a negative value (ie., < 0)
 */
int32_t count_arraylist(a_list_ptr a_list);


/*
 * to insert data_pointer based on the index position
 */
// void* insert_into_arraylist(a_list_ptr a_list, void *data, int32_t index);

/*
 * to get the index position based on the value
 */
// int32_t get_index_from_arraylist(a_list_ptr a_list, void *value, compare_function fn_compare);

/*
 * to remove data based on the index position
 */
// int remove_from_arraylist(a_list_ptr a_list, int32_t index, free_function fn_free);

/*
 * to replace data_pointer to a new data_pointer based on its index position
 */
// void* replace_data_in_arraylist(a_list_ptr a_list, void *data, int32_t index, free_function fn_free);

#endif
