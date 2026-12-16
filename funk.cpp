#include "list_header.h"

int ListPushAfter(list_node_t* list_node, list_elem elem, size_t index)
{
    assert(list_node != NULL);

    if (index >= list_len)
        return ERROR_INDEX;

    if (index != 0 && list_node->prev[index] == -1)
        return ERROR_INDEX;

    if (list_node->free == 0)
        return ERROR_FULL;

    size_t new_index = list_node->free;
    int right_index = list_node->next[index];


    list_node->free = (size_t) list_node->next[new_index];

    list_node->data[new_index] = elem;
    list_node->prev[new_index] = (int) index;
    list_node->next[new_index] = right_index;

    list_node->next[index] = (int)new_index;
    list_node->prev[right_index] = (int)new_index;

    list_node->head = (size_t)list_node->next[0];
    list_node->tail = (size_t)list_node->prev[0];
    list_node->size++;

    return LIST_OK;
}

int ListDelete(list_node_t* list_node, size_t index)
{
    assert(list_node != NULL);

    if (index == 0 || index >= list_len)
        return ERROR_INDEX;

    if (list_node->prev[index] == -1)
        return ERROR_INDEX;

    int left_index = list_node->prev[index];
    int right_index = list_node->next[index];

    list_node->next[left_index] = right_index;
    list_node->prev[right_index] = left_index;

    list_node->data[index] = POISON;
    list_node->prev[index] = -1;
    list_node->next[index] = (int) list_node->free;
    list_node->free = index;

    list_node->head = (size_t) list_node->next[0];
    list_node->tail = (size_t) list_node->prev[0];
    list_node->size--;

    return LIST_OK;
}

void ListInitialize(list_node_t* list_node)
{
    assert(list_node != NULL);

    for (size_t i = 0; i < list_len; i++)
    {
        list_node->data[i] = POISON;
        list_node->prev[i] = -1;

        if (i + 1 < list_len)
            list_node->next[i] = (int)(i + 1);
        else
            list_node->next[i] = 0;
    }

    list_node->data[0] = 0;
    list_node->next[0] = 0;
    list_node->prev[0] = 0;

    list_node->head = 0;
    list_node->tail = 0;
    list_node->free = 1;
    list_node->size = 0;
}

