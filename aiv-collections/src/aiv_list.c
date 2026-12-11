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
    aiv_list_node_t* prev = NULL;

    for(int i = 0; i < l->count; ++i)
    {
        if (node->data == item)
        {
            if (node == l->head)
            {
                if (l->count == 1)
                    l->head = NULL;
                else
                    l->head = node->next;
                free(node);
                l->count--;
                return;
            }
            prev->next = node->next;
            free(node);
            l->count--;
            return;
        }    
        else
        {
            prev = node;
            node = node->next;
        }
    }
}

void* aiv_list_at(aiv_list_t* l, size_t index)
{
    if (index >= l->count) return NULL;
    if (index == 0) return l->head->data;
    if (index == l->count - 1) return l->tail->data;
    int counter = 1;
    aiv_list_node_t* current = l->head->next;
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
    if (current)
    {
        aiv_list_node_t* next = current->next;
        while(next != NULL)
        {
            free(current);
            current = next;
            next = next->next;
        }
        free(current);
    }
    l->head = NULL;
    l->tail = NULL;
    l->count = 0;
}