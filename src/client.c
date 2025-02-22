/*
 * client.c
 *
 * created on: 2025-12-21
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <string.h>

#include "list.h"
#include "arraylist.h"

static int test_list();
static int test_array_list();
static int compare_data(const void *data1, const void *data2);

int
main(void)
{
    test_list();
    test_array_list();
}

static int
test_list()
{
    int index;
    char *word[] = {"hello", "duck", "welcome", "test", "book", "single", "abcd", "hello", NULL};
    list_ptr list = create_list();
    char *data;

    puts("testing: list...!");
    if (list == NULL) {
        puts("list creation failed!");
        return 1;
    }

    for (index = 0; word[index] != NULL ; index++) {
        if (add_into_list(list, word[index]) == NULL) {
            puts("add list: failed!");
        }
    }
    puts("added into list...");

    puts("sort...");
    sort_list(list, compare_data);

    if (search_list(list, "abcd", compare_data) != NULL) {
        puts("found: abcd");
    } else {
        puts("Not found: abcd");
    }

    if (search_list(list, "done", compare_data) != NULL) {
        puts("found: done");
    } else {
        puts("Not found: done");
    }

    printf("count: %d\n", count_list(list));

    if (remove_from_list(list, "abcd", compare_data, NULL) == 0) {
        puts("successfully removed: abcd");
    } else {
        puts("failed to remove: abcd");
    }

    puts("list data...");
    iterate_list_set_head(list);
    while ((data = iterate_list_next(list)) != NULL) {
        puts(data);
    }

    puts("list data reverse...");
    iterate_list_set_tail(list);
    while ((data = iterate_list_prev(list)) != NULL) {
        puts(data);
    }

    free_list(list, NULL); /* Note: the data elements shouldn't be freed. Hence, NULL */
    puts("successfully tested list!\n");
    return 0;
}

static int
test_array_list()
{
    int index;
    char *word[] = {"hello", "duck", "welcome", "test", "book", "single", "abcd", "hello", NULL};
    a_list_ptr a_list = create_arraylist();

    puts("testing: array list...!");
    if (a_list == NULL) {
        puts("array list: failed to create!");
        return 1;
    }

    for (index = 0; word[index] != 0; index++) {
        if (add_into_arraylist(a_list, word[index]) == NULL) {
            puts("insertion failed...");
        }
    }
    puts("successfully added elements...");

    printf("total count: %d\n", count_arraylist(a_list));

    if (search_arraylist(a_list, "abcd", compare_data) == NULL) {
        puts("Not found: abcd");
    } else {
        puts("found: abcd");
    }

    if (search_arraylist(a_list, "done", compare_data) == NULL) {
        puts("Not found: done");
    } else {
        puts("found: done");
    }

    puts("sort...");
    sort_arraylist(a_list, compare_data);

    for (index = 0; index < count_arraylist(a_list); index++) {
        puts(get_data_from_arraylist(a_list, index));
    }

    free_arraylist(a_list, NULL); /* Note: the data elements shouldn't be freed. Hence, NULL */
    puts("successfully tested array list...!\n");
    return 0;
}

static int
compare_data(const void *data1, const void *data2)
{
    return strcmp((char *)data1, (char *)data2);
}
