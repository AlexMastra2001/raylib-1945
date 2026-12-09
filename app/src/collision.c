#include "collision.h"
#include <stdio.h>

void collision_manager_init(collision_manager_t* cm)
{
    aiv_list_init(&cm->colliders);
}

void collision_manager_sub(collision_manager_t* cm, collider_t* c)
{
    aiv_list_add(&cm->colliders, c);
}

void collision_manager_unsub(collision_manager_t* cm, collider_t* c)
{
    aiv_list_remove(&cm->colliders, c);
}

void collision_manager_update(collision_manager_t* cm)
{
    for (int i = 0; i < cm->colliders.count - 1; ++i)
    {
        for (int j = i + 1; j < cm->colliders.count; ++j)
        {
            collider_t* coll1 = (collider_t*)aiv_list_at(&cm->colliders, i);
            collider_t* coll2 = (collider_t*)aiv_list_at(&cm->colliders, j);
            if (coll1->mask & coll2->layer)
            {
                if (CheckCollisionRecs(coll1->bounds, coll2->bounds)) printf("1 collided with 2\n");
            }

            if (coll2->mask & coll1->layer)
            {
                if (CheckCollisionRecs(coll1->bounds, coll2->bounds)) printf("2 collided with 1\n");
            }
        }
    }
}

void collision_manager_destroy(collision_manager_t* cm)
{
    aiv_list_destroy(&cm->colliders);
}