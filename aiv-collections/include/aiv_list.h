#ifndef AIV_LIST_H
#define AIV_LIST_H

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

_DLL_EXPORT typedef struct aiv_list_node
{
    void* data;
    struct aiv_list_node* next;
} aiv_list_node_t;

_DLL_EXPORT typedef struct aiv_list
{
    aiv_list_node_t* head;
    aiv_list_node_t* tail;
    size_t count;
} aiv_list_t;

_DLL_EXPORT void aiv_list_init(aiv_list_t* l);

_DLL_EXPORT void aiv_list_add(aiv_list_t* l, void* item);

_DLL_EXPORT void aiv_list_remove(aiv_list_t* l, void* item);

_DLL_EXPORT void* aiv_list_at(aiv_list_t* l, size_t index);

_DLL_EXPORT bool aiv_list_is_empty(aiv_list_t* l);

_DLL_EXPORT void aiv_list_destroy(aiv_list_t* l);

#endif // AIV_LIST_H