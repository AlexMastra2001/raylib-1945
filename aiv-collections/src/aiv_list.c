#include "aiv_list.h"
#include <stdlib.h>

void aiv_list_init(aiv_list_t* l)
{
    l->head = NULL;
    l->tail = NULL;
    l->count = 0;
}

void aiv_list_add(aiv_list_t* l, void* item)
{
    aiv_list_node_t* node = (aiv_list_node_t*)malloc(sizeof(aiv_list_node_t));
    node->data = item;
    node->next = NULL;

    if(aiv_list_is_empty(l))
    {
        l->head = node;
        l->tail = node;
    }
    else
    {
        l->tail->next = node;
        l->tail = node;
    }
    l->count++;
}

void aiv_list_remove(aiv_list_t* l, void* item)
{
    aiv_list_node_t* node = l->head;
    if (node == NULL) return;
    if (node->data == item)
    {
        node = node->next;
        free(l->head);
        l->head = node;
        l->count--;
        return;
    }
    aiv_list_node_t* next = node->next;
    while (next != NULL)
    {
        if (next->data == item)
        {
            node->next = next->next;
            free(next);
            l->count--;
            return;
        }
        node = next;
        next = next->next;
    }
}

void* aiv_list_at(aiv_list_t* l, size_t index)
{
    if (index >= l->count) return NULL;
    if (index == l->count - 1) return l->tail->data;
    int counter = 0;
    aiv_list_node_t* current = l->head;
    while (counter < index)
    {
        current = current->next;
        counter++;
    }
    return current->data;
}

bool aiv_list_is_empty(aiv_list_t* l)
{
    return l->count == 0;
}

void aiv_list_destroy(aiv_list_t* l)
{
    aiv_list_node_t* current = l->head;
    while(current != NULL)
    {
        aiv_list_node_t* next = current->next;
        free(current);
        current = next;
    }
    l->head = NULL;
    l->tail = NULL;
    l->count = 0;
}