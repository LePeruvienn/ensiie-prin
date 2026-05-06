#include "camera.h"

#include <stdlib.h>
#include <math.h>


#define M_PI 3.14159265358979323846

struct camera_s {
	vec position;   // position de la caméra dans le monde
	vec target;     // point visé par la caméra
	float fov;      // champ de vision en degrés
};

// Crée et initialise une caméra
camera create_camera(float px, float py, float pz,
                     float tx, float ty, float tz,
                     float fov)
{
	camera c = malloc(sizeof(struct camera_s));
	c->position = create_vec3(px, py, pz);
	c->target = create_vec3(tx, ty, tz);
	c->fov = fov;
	return c;
}

// Libère la caméra
void free_camera(camera c)
{
	free_vec(c->position);
	free_vec(c->target);
	free(c);
}

vec camera_get_position(camera c)
{
	return c->position;
}

vec camera_get_target(camera c)
{
	return c->target;
}

float camera_get_fov(camera c)
{
	return c->fov;
}

void camera_set_position(camera c, float x, float y, float z)
{
	vec_set_xyz(c->position, x, y, z);
}

void camera_set_target(camera c, float x, float y, float z)
{
	vec_set_xyz(c->target, x, y, z);
}

// Projection perspective 3D -> 2D
int camera_project(camera c, float wx, float wy, float wz,
                   int img_w, int img_h, int *px, int *py)
{
	// Calcul du repère caméra
	vec forward = vec_substract(c->target, c->position);
	vec_normalize_inplace(forward);

	// On prend Z comme axe vertical du monde
	vec world_up = create_vec3(0, 0, 1);

	vec right = vec3_cross(forward, world_up);
	float right_len = vec_length(right);

	// Si la caméra regarde pile vers le haut ou le bas
	if (right_len < 0.001f) {
		free_vec(world_up);
		world_up = create_vec3(0, 1, 0);
		free_vec(right);
		right = vec3_cross(forward, world_up);
	}
	vec_normalize_inplace(right);

	vec up = vec3_cross(right, forward);
	vec_normalize_inplace(up);

	// Position du point par rapport à la caméra
	vec point = create_vec3(wx, wy, wz);
	vec rel = vec_substract(point, c->position);

	// Coordonnées dans le repère caméra
	float x_cam = vec_dot(rel, right);
	float y_cam = vec_dot(rel, up);
	float z_cam = vec_dot(rel, forward);

	free_vec(forward);
	free_vec(world_up);
	free_vec(right);
	free_vec(up);
	free_vec(point);
	free_vec(rel);

	// Point derrière la caméra
	if (z_cam <= 0.01f) {
		return 0;
	}

	// Projection perspective avec le fov
	float fov_rad = c->fov * M_PI / 180.0f;
	float focal = 1.0f / tanf(fov_rad / 2.0f);

	float x_proj = (x_cam * focal) / z_cam;
	float y_proj = (y_cam * focal) / z_cam;

	// Passage en coordonnées pixel
	*px = (int)((x_proj + 1.0f) * 0.5f * (img_w - 1));
	*py = (int)((1.0f - y_proj) * 0.5f * (img_h - 1));

	// Vérification des bornes de l'image
	if (*px < 0 || *px >= img_w || *py < 0 || *py >= img_h) {
		return 0;
	}

	return 1;
}

// Translation : déplace la caméra et le point visé ensemble
void camera_translate(camera c, float dx, float dy, float dz)
{
	vec offset = create_vec3(dx, dy, dz);
	vec_add_inplace(c->position, offset);
	vec_add_inplace(c->target, offset);
	free_vec(offset);
}

// Orbite : tourne la caméra autour du point visé dans le plan XY
void camera_orbiter(camera c, float angle)
{
	// Vecteur du target vers la caméra
	vec rel = vec_substract(c->position, c->target);

	float x = vec_get_x(rel);
	float y = vec_get_y(rel);
	float z = vec_get_z(rel);

	// Rotation autour de Z
	float cos_a = cosf(angle);
	float sin_a = sinf(angle);

	float nx = x * cos_a - y * sin_a;
	float ny = x * sin_a + y * cos_a;

	// Nouvelle position = target + vecteur tourné
	vec_set_xyz(c->position,
	            vec_get_x(c->target) + nx,
	            vec_get_y(c->target) + ny,
	            vec_get_z(c->target) + z);

	free_vec(rel);
}
