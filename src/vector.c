#include "vector.h"
#include "logger.h"

#include <stdlib.h>
#include <math.h>

struct vec
{
    float* buf;
    unsigned int size;
};

vec create_vec(unsigned int size)
{
    vec v = malloc(sizeof(struct vec));
    float* buf = malloc(sizeof(float) * size);

    v->size = size;
    v->buf = buf;

    return v;
}

void destroy_vec(vec v)
{
    free(v->buf);
    free(v);
}

float vec_get_value(vec v, unsigned int index)
{
    // ERROR !! BAD VALUE
    if (index >= v->size)
    {
        LOG_ERROR("Index >= vector size ! Returned 0.0.");
        return 0.0;
    }

    return v->buf[index];
}

float vec_get_x(vec v)
{
    return vec_get_value(v, 0);
}

float vec_get_y(vec v)
{
    return vec_get_value(v, 1);
}

float vec_get_z(vec v)
{
    return vec_get_value(v, 2);
}

float vec_get_w(vec v)
{
    return vec_get_value(v, 3);
}

float vec_get_norm(vec v)
{
    float sum = 0.0;

    for (unsigned int i = 0; i < v->size; i++)
    {
        sum += v->buf[i] * v->buf[i];
    }

    return sqrtf(sum);
}


void vec_set_value(vec v, unsigned int index, float value)
{
    // ERROR !! BAD VALUE
    if (index >= v->size)
    {
        LOG_ERROR("Index >= vector size ! Returned 0.0.");
        return;
    }

    v->buf[index] = value;
}

void vec_set_values(vec v, float* buf, unsigned int size)
{
    // ERROR !! BAD VALUE
    if (size > v->size)
    {
        LOG_ERROR("Size > vector size !");
        return;
    }

    for (unsigned int i = 0; i < size; i++)
    {
        v->buf[i] = buf[i];
    }
}

void vec_set_x(vec v, float value)
{
    vec_set_value(v, 0, value);
}

void vec_set_y(vec v, float value)
{
    vec_set_value(v, 1, value);
}

void vec_set_z(vec v, float value)
{
    vec_set_value(v, 2, value);
}

void vec_set_w(vec v, float value)
{
    vec_set_value(v, 3, value);
}

void vec_set_xy(vec v, float x, float y)
{
    // ERROR !! BAD VALUE
    if (v->size < 2)
    {
        LOG_ERROR("vector size < 2");
        return;
    }

    v->buf[0] = x;
    v->buf[1] = y;
}

void vec_set_xyz(vec v, float x, float y, float z)
{
    // ERROR !! BAD VALUE
    if (v->size < 3)
    {
        LOG_ERROR("vector size < 3");
        return;
    }

    v->buf[0] = x;
    v->buf[1] = y;
    v->buf[2] = z;
}

void vec_set_xyzw(vec v, float x, float y, float z, float w)
{
    // ERROR !! BAD VALUE
    if (v->size < 4)
    {
        LOG_ERROR("vector size < 4");
        return;
    }

    v->buf[0] = x;
    v->buf[1] = y;
    v->buf[2] = z;
    v->buf[3] = w;
}

void vec_add_to(vec v1, vec v2)
{
    // ERROR !! BAD VALUE
    if (v1->size != v2->size)
    {
        LOG_ERROR("Vectors sizes doesnt match !");
        return;
    }

    for (unsigned int i = 0; i < v1->size; i++)
    {
        v1->buf[i] += v2->buf[i];
    }
}

void vec_substract_to(vec v1, vec v2)
{
    // ERROR !! BAD VALUE
    if (v1->size != v2->size)
    {
        LOG_ERROR("Vectors sizes doesnt match !");
        return;
    }

    for (unsigned int i = 0; i < v1->size; i++)
    {
        v1->buf[i] -= v2->buf[i];
    }
}

void vec_scal_to(vec v, float lambda)
{
    for (unsigned int i = 0; i < v->size; i++)
    {
        v->buf[i] *= lambda;
    }
}

void vec_normalize(vec v)
{
    float norm = vec_get_norm(v);
    vec_scal_to(v, 1 / norm);
}

float vec_dot(vec v1, vec v2)
{
    // ERROR !! BAD VALUE
    if (v1->size != v2->size)
    {
        LOG_ERROR("Vectors size doesnt match ! Returned 0.0.");
        return 0.0;
    }

    float sum = 0.0;

    for (unsigned int i = 0; i < v1->size; i++)
    {
        sum += v1->buf[i] * v2->buf[i];
    }

    return sum;
}
