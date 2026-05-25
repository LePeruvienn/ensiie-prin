#ifndef MESH_H
#define MESH_H

typedef struct vertex vertex;
typedef struct mesh* mesh;

struct vertex
{
	float x;
	float y;
	float z;
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
};

mesh create_cube();
mesh create_line(vertex* vertices, unsigned int size);
void destroy_mesh(mesh m);

void load_mesh_data(mesh m);

void draw_mesh(mesh m, unsigned int amount);
void draw_lines(mesh m, unsigned int amount );

unsigned int get_mesh_indices_amount(mesh m);

#endif // MESH_H
