#ifndef MESH_H
#define MESH_H

#include "vertex.h"
#include "vertex_layout.h"

typedef struct mesh* mesh;

mesh create_cube();
mesh create_sphere(float R, unsigned int lat_amount, unsigned int long_amount);
mesh create_line(vertex* vertices, unsigned int size);
void destroy_mesh(mesh m);

void load_mesh_data(mesh m);

void draw_mesh(mesh m, unsigned int amount);
void draw_lines(mesh m, unsigned int amount );

unsigned int get_mesh_indices_amount(mesh m);
vertex_layout get_mesh_vertex_layout(mesh m);

#endif // MESH_H
