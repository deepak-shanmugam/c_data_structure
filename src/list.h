/*
 * list.h
 *
 * created on: 2025-02-17
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

/* incomplete datatype definition */
typedef struct list* list_ptr;

/* function pointers definition */
typedef int (*compare_function)(const void *data1, const void *data2);
typedef void (*free_function)(void *data);


/*
 * to create an instance of the list (doubly linked list)
 *
 * success: returns a valid pointer to the list instance (non-null)
 * failure: returns NULL
 */
list_ptr create_list();

/*
 * to free the list structure and all the data element pointed by the list
 * 1. list - instance of the list
 * 2. fn_free - function to free each data element (if NULL, it will ignore the data)
 */
void free_list(list_ptr list, free_function fn_free);

/*
 * to add the data element (data_pointer) at the end of the list
 * 1. list - instance of the list
 * 2. data - pointer to the data_element to be stored in the list
 *
 * success: returns the void *data (the same pointer sent)
 * failure: returns NULL
 */
void* add_into_list(list_ptr list, void *data);

/*
 * to add the data element (data_pointer) in a sorted way
 * 1. list - instance of the list
 * 2. data - pointer to the data_element to be stored in the list
 * 3. fn_compare - function to compare two data_element based on its pointer
 *
 * success: returns the void *data (the same pointer sent)
 * failure: returns NULL
 */
void* add_sorted_into_list(list_ptr list, void *data, compare_function fn_compare);

/*
 *
 */
// void* insert_into_list(list_ptr list, void *data, int index);

/*
 * to remove the data_element pointed by the list based on its value
 * 1. list - instance of the list
 * 2. data - pointer to the data_element to be stored in the list
 * 3. fn_compare - function to compare data_element_pointer with a pointer to the value
 * 4. fn_free - function to free the data element (if NULL, it just remove but not free them)
 *
 * success: returns zero (0)
 * failure: returns non-zero
 */
int remove_from_list(list_ptr list, void *value, compare_function fn_compare, free_function fn_free);

/*
 *
 */
// int remove_occurrence_from_list(list_ptr list, void *data, compare_function fn_compare, free_function fn_free);

/*
 * to search the data_element pointed by the list based on a value
 * 1. list - instance of the list
 * 2. value - pointer to the value
 * 3. fn_compare - function to compare data_element_pointer with a value_pointer
 *
 * success: returns pointer of the data_element
 * failure: returns NULL (if not found, or error)
 */
void* search_list(list_ptr list, void *value, compare_function fn_compare);

/*
 * to sort the elements in the list
 * 1. list - instance of the list
 * 2. fn_compare - function to compare two data_element_pointer
 */
void sort_list(list_ptr list, compare_function fn_compare);

/*
 * to get the number of elements present in the list
 * 1. list - instance of the list
 *
 * success: returns no.of elements present (i.e., >= 0)
 * failure: returns negative value (i.e., < 0)
 */
int count_list(list_ptr list);

/*
 * set of functions to iterate the list
 * 1. set the iterator to point to the head of the list
 * 2. set the iterator to point to the tail of the list
 * 3. to get the current data_pointer and then iterator to the next element
 * 4. to get the current data_pointer and then iterator to the previous element
 * 5. to delete the current data_pointer and then iterator to the next element
 *
 * returns NULL, if the iterator reaches any end
 */
void iterate_list_set_head(list_ptr list);
void iterate_list_set_tail(list_ptr list);
void* iterate_list_next(list_ptr list);
void* iterate_list_prev(list_ptr list);
int iterate_list_delete(list_ptr list, free_function fn_free);


/*
 * future development idea:
 * 1. merge list (second list will be gone)
 * 2. append list (retains the second list)
 * 3. copy list (retains the second list)
 * 4. split list
 */

#endif
