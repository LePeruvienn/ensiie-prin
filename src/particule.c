
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <particule.h>

struct particule_s {

	vec pos;
	vec vel;

	float masse; // pour a = F/m
};


particule create_particule(float x, float y, float z,
                           float vx, float vy, float vz, float masse)
{
	particule p = malloc(sizeof(struct particule_s)); // Alloue assez d'espace pour une particule

	p->pos = create_vec3(x, y ,z);
	p->vel = create_vec3(vx, vy ,vz);

	p->masse = masse;

	return p;
}

void free_particule(particule p)
{
	free_vec(p->pos);
	free_vec(p->vel);
	free(p);
}

float distanceve(particule p1, particule p2) {
	return vec_dist(p1->pos, p2->pos);
}

// Ajoute à la position le produit entre le temps et la vitesse de la particule
void move(particule p, float dt)
{
	vec v = vec_scale(p->vel, dt);
	vec_add_inplace(p->pos, v);
	free_vec(v);
}



vec get_pos(particule p)
{
    return p->pos;
}

vec get_vel(particule p)
{
    return p->vel;
}

float get_x(particule p)
{
	return vec_get_x(p->pos);
}

float get_y(particule p)
{
	return vec_get_y(p->pos);
}

float get_z(particule p)
{
	return vec_get_z(p->pos);
}

float get_vx(particule p)
{
	return vec_get_x(p->vel);
}

float get_vy(particule p)
{
	return vec_get_y(p->vel);
}

float get_vz(particule p)
{
	return vec_get_z(p->vel);
}

float get_masse(particule p)
{
	return p->masse;
}

void set_position(particule p, float x, float y, float z)
{
	vec_set_xyz(p->pos, x, y, z);
}

void set_speed(particule p, float x, float y, float z)
{
	vec_set_xyz(p->vel, x, y, z);
}
