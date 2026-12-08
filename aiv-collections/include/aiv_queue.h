#ifndef AIV_QUEUE_H
#define AIV_QUEUE_H

#include <stdbool.h>

#ifdef BUILD_DLL
// DYNAMIC LIBRARY
#ifdef _WIN32
#define _DLL_EXPORT __declspec(dllexport)
#else
#define _DLL_EXPORT
#endif // _WIN32
#else
#define _DLL_EXPORT
#endif // BUILD_DLL

_DLL_EXPORT typedef struct
{
    void* items;
    size_t count;
    size_t capacity;
    size_t item_size;
} aiv_queue_t;

_DLL_EXPORT void aiv_queue_init(aiv_queue_t* q, size_t item_size);

_DLL_EXPORT void aiv_queue_enqueue(aiv_queue_t* q, void* item);

_DLL_EXPORT void* aiv_queue_dequeue(aiv_queue_t* q);

_DLL_EXPORT bool aiv_queue_is_empty(aiv_queue_t* q);

_DLL_EXPORT void aiv_queue_destroy(aiv_queue_t* q);

#endif // AIV_QUEUE_H