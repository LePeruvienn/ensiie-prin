#ifndef VECTOR_H
#define VECTOR_H

typedef struct vec3* vec3;

void vec3_add_to(vec3 v1, vec3 v2);
void vec3_substract_to(vec3 v1, vec3 v2);

void vec3_scal_to(vec3 v1, float lambda);

#endif // VECTOR_H
