#include "aiv_queue.h"
#include <stdlib.h>
#include <stdint.h>

void aiv_queue_init(aiv_queue_t* q, size_t item_size)
{
    q->items = NULL;
    q->count = 0;
    q->capacity = 0;
    q->item_size = item_size;
}

void aiv_queue_enqueue(aiv_queue_t* q, void* item)
{
    if (q->count == q->capacity)
    {
        size_t new_capacity = q->capacity == 0 ? 8 : q->capacity * 2;
        q->items = realloc(q->items, new_capacity * q->item_size);
        q->capacity = new_capacity;
    }

    size_t index = q->count;
    q->count++;

    uint8_t* dest = (uint8_t*)q->items + index * q->item_size;
    memcpy(dest, item, q->item_size);
}

void* aiv_queue_dequeue(aiv_queue_t* q)
{
    if (aiv_queue_is_empty(q)) return NULL;
    uint8_t* item = (uint8_t*)malloc(q->item_size);
    memcpy(item, (uint8_t*)q->items, q->item_size);
    q->count--;
    for (int i = 0; i < q->count; ++i)
    {
        uint8_t* src = (uint8_t*)q->items + (i + 1) * q->item_size;
        uint8_t* dest = (uint8_t*)q->items + i * q->item_size;
        memcpy(dest, src, q->item_size);
    }
    return item;
}

bool aiv_queue_is_empty(aiv_queue_t* q)
{
    return q->count == 0;
}

void aiv_queue_destroy(aiv_queue_t* q)
{
    free(q->items);
    q->items = NULL;
    q->count = 0;
    q->capacity = 0;
    q->item_size = 0;
}