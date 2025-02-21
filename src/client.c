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
    //test_array_list();
}

static int
test_list()
{
    int index;
    char *word[] = {"hello", "hi", "welcome", "abcd", "testing", "book", NULL};
    list_ptr list = create_list();
    char *data;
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
    printf("count: %d\n", count_list(list));\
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
    free_list(list, NULL);
    puts("successfully tested list!\n");
    return 0;
}

static int
test_array_list()
{
    puts("array_list: to test!");
    return 0;
}

static int
compare_data(const void *data1, const void *data2)
{
    return strcmp((char *)data1, (char *)data2);
}
