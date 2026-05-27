#ifndef VERTEX_H
#define VERTEX_H

typedef struct vertex vertex;
typedef struct vertex_nc vertex_nc;

struct vertex
{
	float x, y, z;
	unsigned char r, g, b, a;
};

struct vertex_nc
{
	float x, y, z;
	float nx, ny, nz;
	unsigned char r, g, b, a;
};

#endif // VERTEX_H
