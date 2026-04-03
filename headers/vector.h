#ifndef VECTOR_H
#define VECTOR_H

typedef struct vec* vec;

vec create_vec(unsigned int size);
void destroy_vec(vec v);

float vec_get_value(vec v, unsigned int index);
float vec_get_x(vec v);
float vec_get_y(vec v);
float vec_get_z(vec v);
float vec_get_w(vec v);

float vec_get_norm(vec v);

void vec_set_value(vec v, unsigned int index, float value);
void vec_set_values(vec v, float* buf, unsigned int size);

void vec_set_xy(vec v, float x, float y);
void vec_set_xyz(vec v, float x, float y, float z);
void vec_set_xyzw(vec v, float x, float y, float z, float w);

void vec_set_x(vec v, float value);
void vec_set_y(vec v, float value);
void vec_set_z(vec v, float value);
void vec_set_w(vec v, float value);

void vec_add_to(vec v1, vec v2);
void vec_substract_to(vec v1, vec v2);
void vec_scal_to(vec v1, float lambda);
void vec_normalize(vec v);

float vec_dot(vec v1, vec v2);

#endif // VECTOR_H
