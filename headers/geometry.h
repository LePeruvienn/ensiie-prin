#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "mesh.h"
#include "glad/glad.h"

typedef struct geometry* geometry;

geometry create_geometry(mesh m);
geometry create_cube_geometry();
geometry create_sphere_geometry(float R, unsigned int lat_amount, unsigned int long_amount);

void free_geometry(geometry g);

void bind_geometry(geometry g);
void unbind_geometry(geometry g);

void draw_geometry(geometry g, GLenum mode);
void draw_geometry_instanced(geometry g, GLenum mode, unsigned int amount);

#endif // GEOMETRY_H
