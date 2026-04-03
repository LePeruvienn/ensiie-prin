#include "vector.h"

struct vec3
{
    float x;
    float y;
    float z;
};

void vec3_add_to(vec3 v1, vec3 v2)
{
    v1->x += v2->x;
    v1->y += v2->y;
    v1->z += v2->z;
}

void vec3_substract_to(vec3 v1, vec3 v2)
{
    v1->x -= v2->x;
    v1->y -= v2->y;
    v1->z -= v2->z;
}


void vec3_scal_to(vec3 v1, float lambda)
{
    v1->x *= lambda;
    v1->y *= lambda;
    v1->z *= lambda;
}
