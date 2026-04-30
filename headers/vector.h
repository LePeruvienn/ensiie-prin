#ifndef VECTOR_H
#define VECTOR_H

#include "stdbool.h"

typedef struct vec* vec;

vec create_vec(unsigned int size);

vec create_vec2(float x, float y);
vec create_vec3(float x, float y, float z);
vec create_vec4(float x, float y, float z, float w);

vec vec_copy(vec v);
void vec_copy_inplace(vec u, vec v);

void free_vec(vec v);

bool vec_same_size(vec u, vec v);
bool vec_equal(vec u, vec v);

unsigned int vec_get_size(vec v);

float vec_get_value(vec v, unsigned int index);
float vec_get_x(vec v);
float vec_get_y(vec v);
float vec_get_z(vec v);
float vec_get_w(vec v);

void vec_set_value(vec v, unsigned int index, float value);
void vec_set_values(vec v, float* buf, unsigned int size);

void vec_set_xy(vec v, float x, float y);
void vec_set_xyz(vec v, float x, float y, float z);
void vec_set_xyzw(vec v, float x, float y, float z, float w);

void vec_set_x(vec v, float value);
void vec_set_y(vec v, float value);
void vec_set_z(vec v, float value);
void vec_set_w(vec v, float value);

float vec_length(vec v);
float vec_dist(vec u, vec v);
float vec_dot(vec u, vec v);

vec vec_add(vec u, vec v);
vec vec_substract(vec u, vec v);
vec vec_scale(vec u, float lambda);
vec vec_normalize(vec v);

void vec_add_inplace(vec u, vec v);
void vec_substract_inplace(vec u, vec v);
void vec_scale_inplace(vec u, float lambda);
void vec_normalize_inplace(vec v);

#endif // VECTOR_H

