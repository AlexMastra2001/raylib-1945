#include "collision.h"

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
            if (!coll1->active || !coll2->active) continue;
            if (coll1->mask & coll2->layer)
            {
                if (CheckCollisionRecs(coll1->bounds, coll2->bounds)) coll1->collided = true;
            }

            if (coll2->mask & coll1->layer)
            {
                if (CheckCollisionRecs(coll1->bounds, coll2->bounds)) coll2->collided = true;
            }
        }
    }
}

void collision_manager_destroy(collision_manager_t* cm)
{
    aiv_list_destroy(&cm->colliders);
}