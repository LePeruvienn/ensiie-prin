#include "camera.h"
#include "vector.h"
#include "matrix.h"

#include <stdlib.h>
#include <math.h>

#define M_PI 3.14159265358979323846

struct camera
{
	vec position;   // position de la caméra dans le monde
	vec target;     // point visé par la caméra

	float yaw;      // rotation haut/bas
	float pitch;    // rotation gauche/droite

	float fov;      // champ de vision en degrés
	float near;     // distance de rendu de début de la caméra
	float far;      // distance de rendu de fin de la caméra
	float aspect;   // ratio largeur/hauteur de la fenêtre
};

// Crée et initialise une caméra
camera create_camera(float px, float py, float pz,
                     float tx, float ty, float tz,
                     float fov, float near, float far,
                     unsigned int window_width, unsigned int window_height)
{
	camera c = malloc(sizeof(struct camera));

	c->position = create_vec3(px, py, pz);
	c->target = create_vec3(tx, ty, tz);

	c->fov = fov;

	c->aspect = (float) window_width / (float) window_height;

	c->near = near;
	c->far = far;

	float ddx = tx - px;
	float ddy = ty - py;
	float ddz = tz - pz;

	c->yaw = atan2f(ddz, ddx);
	c->pitch = atan2f(ddy, sqrtf(ddx*ddx + ddz*ddz));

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

float camera_get_aspect(camera c)
{
	return c->aspect;
}

float camera_get_near(camera c)
{
	return c->near;
}

float camera_get_far(camera c)
{
	return c->far;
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
	// vecteur direction de vue c
	vec c_dir = vec_substract(c->target, c->position);
	vec_normalize_inplace(c_dir);

	// axe vertical du monde Z
	vec Z = create_vec3(0.0f, 0.0f, 1.0f);

	// axe horizontal R_raw = c x Z
	vec R_raw = vec3_cross(c_dir, Z);
	float R_len = vec_length(R_raw);

	// CAS : la caméra regarde pile vers le haut ou le bas
	if (R_len < 0.001f) {
		free_vec(Z);
		Z = create_vec3(0.0f, 1.0f, 0.0f);
		free_vec(R_raw);
		R_raw = vec3_cross(c_dir, Z);
	}
	vec_normalize_inplace(R_raw);
	vec R = R_raw;

	// axe vertical de l'écran U = R x c
	vec U = vec3_cross(R, c_dir);
	vec_normalize_inplace(U);

	// calcul de w et h physiques à la distance z=1 en fonction du FOV 
	float fov_rad = c->fov * M_PI / 180.0f;
	float w_screen = 2.0f * tanf(fov_rad / 2.0f);
	float h_screen = w_screen * ((float)img_h / (float)img_w);

	// vecteur caméra vers particule v = P - C
	vec P = create_vec3(wx, wy, wz);
	vec v = vec_substract(P, c->position);

	// test de profondeur z = v . c
	float z = vec_dot(v, c_dir);

	if (z <= 0.0f) {
		// libération mémoire
		free_vec(c_dir); free_vec(Z); free_vec(R); free_vec(U);
		free_vec(P); free_vec(v);
		return 0; // Derrière la caméra
	}

	// projection sur l'écran plan
	float X_screen = vec_dot(v, R) / z;
	float Y_screen = vec_dot(v, U) / z;

	// verifs des bornes de l'écran physique
	if (X_screen < -(w_screen / 2.0f) || X_screen > (w_screen / 2.0f) ||
	    Y_screen < -(h_screen / 2.0f) || Y_screen > (h_screen / 2.0f)) {
		free_vec(c_dir); free_vec(Z); free_vec(R); free_vec(U);
		free_vec(P); free_vec(v);
		return 0; // Hors du champ
	}

	// conversion en pixels 
	*px = (int)floorf(((X_screen + (w_screen / 2.0f)) / w_screen) * (float)img_w);
	*py = (int)floorf((((h_screen / 2.0f) - Y_screen) / h_screen) * (float)img_h);

	// nettoyage mémoire total
	free_vec(c_dir); free_vec(Z); free_vec(R); free_vec(U);
	free_vec(P); free_vec(v);

	// verif finale des bornes de l'image
	if (*px < 0 || *px >= img_w || *py < 0 || *py >= img_h) {
		return 0;
	}
	
	return 1;
}

void camera_translate(camera c, float dx, float dy, float dz)
{
	vec forward_raw = vec_substract(c->target, c->position);
	vec forward = vec_normalize(forward_raw);

	vec world_up = create_vec3(0.f, 1.f, 0.f);
	vec right_raw = vec3_cross(forward, world_up);
	vec right = vec_normalize(right_raw);

	vec up = vec3_cross(right, forward);

	// Déplacement en fonction combinaison des axes actuelle
	vec_scale_inplace(right,   dx);
	vec_scale_inplace(up,      dy);
	vec_scale_inplace(forward, dz);

	vec_add_inplace(c->position, right);
	vec_add_inplace(c->position, up);
	vec_add_inplace(c->position, forward);

	vec_add_inplace(c->target, right);
	vec_add_inplace(c->target, up);
	vec_add_inplace(c->target, forward);


	free_vec(forward_raw);
	free_vec(right_raw);
	free_vec(world_up);
	free_vec(forward);
	free_vec(right);
	free_vec(up);
}

void camera_rotate(camera c, float dyaw, float dpitch)
{
	c->yaw   += dyaw;
	c->pitch += dpitch;

	// clamp le pitch pour éviter le flip
	if (c->pitch >  M_PI / 2.0f - 0.001f) c->pitch =  M_PI / 2.0f - 0.001f;
	if (c->pitch < -M_PI / 2.0f + 0.001f) c->pitch = -M_PI / 2.0f + 0.001f;

	float cp = cosf(c->pitch);
	float dx = cp * cosf(c->yaw);
	float dz = cp * sinf(c->yaw);
	float dy = sinf(c->pitch);

	vec_set_xyz(c->target, vec_get_x(c->position) + dx,
	                       vec_get_y(c->position) + dy,
	                       vec_get_z(c->position) + dz);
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

void set_camera_aspect(camera c, unsigned int window_width, unsigned int window_height)
{
	c->aspect = (float) window_width / (float) window_height;
}

mat4 get_camera_view(camera c)
{
	vec forward = vec_substract(c->target, c->position);
	vec_normalize_inplace(forward);

	vec world_up = create_vec3(0.f, 1.f, 0.f);
	vec right = vec3_cross(forward, world_up);
	vec_normalize_inplace(right);

	vec up = vec3_cross(right, forward);

	float rx = vec_get_x(right),   ry = vec_get_y(right),   rz = vec_get_z(right);
	float ux = vec_get_x(up),      uy = vec_get_y(up),      uz = vec_get_z(up);
	float fx = vec_get_x(forward), fy = vec_get_y(forward), fz = vec_get_z(forward);

	float tx = -vec_dot(right,   c->position);
	float ty = -vec_dot(up,      c->position);
	float tz = -vec_dot(forward, c->position);

	free_vec(world_up);
	free_vec(forward);
	free_vec(right);
	free_vec(up);

	// Déjà bien en column order ! Pas besoin de transpose 
	return create_mat4(rx,  ux,  -fx,  0.f,
	                   ry,  uy,  -fy,  0.f,
	                   rz,  uz,  -fz,  0.f,
	                   tx,  ty,  -tz,  1.f);
}

mat4 get_camera_projection(camera c)
{
	float fov_rad = c->fov * (M_PI / 180.0f);
	float f  = 1.0f / tanf(fov_rad * 0.5f);
	float nf = 1.0f / (c->near - c->far);

	// Déjà bien en column order ! Pas besoin de transpose 
	mat4 proj = create_mat4(
		f / c->aspect,  0.f,  0.f,                          0.f,
		0.f,            f,    0.f,                          0.f,
		0.f,            0.f,  (c->far + c->near) * nf,     -1.f,
		0.f,            0.f,  (2.f * c->far * c->near) * nf, 0.f
	);

	return proj;
}

