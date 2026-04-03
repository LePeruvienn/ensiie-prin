#include "environment.h"
#include "particule.h"
#include "distribution.h"
#include <stdlib.h>
#include <math.h>

#define M_PI 3.14159265358979323846
#define K_REP    500.0f
#define K_OBJ    800.0f
#define K_FROT     0.8f
#define EPSILON    0.01f

struct env_s {
	int n;						// Nb particules
	float w; 					// Largeur
	float h;					// Hauteur
	float r;					// Rayon d'interaction
	float dt;					// Durée d'une iteration
	particule* particules;		// Tableau de pointeurs struct particules
};

env create_environment(int n, float w, float h, float r, float dt) {
	
	env environment = malloc(sizeof(struct env_s));

	environment->n = n;
	environment->w = w;
	environment->h = h;
	environment->r = r;
	environment->dt = dt;

	// Malloc pour la list de particules
	environment->particules = malloc(n * sizeof(particule));

	// Initialisation au centre (w/2,h/2)
	for (int i = 0; i < n; i++) {
		environment->particules[i] = create_particule(
										environment->w/2,
										environment->h/2,
										1,
										0,
										2);
	}

	return environment;
}

void free_environment(env environment) {
	
	// Libérer les particules
	for (int i = 0; i < environment->n; i++) {
		free_particule(environment->particules[i]); 
	}

	// Libérer le tableau de particules
	free(environment->particules);

	// Libérer l'environnement
	free(environment);
}

int get_n(env environment) {
	return environment->n;
}

particule get_particule(env environment, int i) {
	return environment->particules[i];
}

float get_w(env environment) {
	return environment->w;
}

float get_h(env environment) {
	return environment->h;
}

float get_dt(env environment) {
	return environment->dt;
}

float get_r(env environment) {
	return environment->r;
} 

float get_somme_forces_x(particule p, env environment) {
    float x  = get_x(p);
    float y  = get_y(p);
    float r  = get_r(environment);
    int   n  = get_n(environment);
    float fx = 0.0f;

    for (int j = 0; j < n; j++) {
        particule voisin = get_particule(environment, j);
        if (voisin == p) continue;

        float dx = x - get_x(voisin);
        float dy = y - get_y(voisin);
        float d2 = dx * dx + dy * dy;

        if (d2 < r * r) {
            float d_c = fmaxf(sqrtf(d2), EPSILON);
            fx += (K_REP / (d_c * d_c)) * (dx / d_c);
        }
    }

    return fx;
}

float get_somme_forces_y(particule p, env environment) {
    float x  = get_x(p);
    float y  = get_y(p);
    float r  = get_r(environment);
    int   n  = get_n(environment);
    float fy = 0.0f;

    for (int j = 0; j < n; j++) {
        particule voisin = get_particule(environment, j);
        if (voisin == p) continue;

        float dx = x - get_x(voisin);
        float dy = y - get_y(voisin);
        float d2 = dx * dx + dy * dy;

        if (d2 < r * r) {
            float d_c = fmaxf(sqrtf(d2), EPSILON);
            fy += (K_REP / (d_c * d_c)) * (dy / d_c);
        }
    }

    return fy;
}

void move_particules(env environment) {
	int n = get_n(environment);
    float r = get_r(environment);
    float w = get_w(environment);
    float h = get_h(environment);
    float dt = get_dt(environment);

	// Pour chaque particule
	for (int i = 0; i < n; i++) {
		particule p = environment->particules[i];
		move(p, dt);

		float x = get_x(p);
		float y = get_y(p);
		float vx = get_vx(p);
		float vy = get_vy(p);
		float masse = get_masse(p);
		float sumX = 0, sumY = 0;
		int nbVoisin = 0;

		// Rebond sur les murs 
		if (x < 0 || x > w) {
			vx = -vx;
			x = (x < 0) ? 0 : w;
			set_position(p, x, y);
			set_speed(p, vx, vy);
		}

		if (y < 0 || y > h) {
			vy = -vy;
			y = (y < 0) ? 0 : h;
			set_position(p, x, y);
			set_speed(p, vx, vy);
		}

		// calcule l'accélération
		float forceX = get_somme_forces_x(p, environment);
		float forceY = get_somme_forces_y(p, environment);
		float ax = forceX / masse;
		float ay = forceY / masse;

		float new_vx = get_vx(p) + (ax * dt);
		float new_vy = get_vy(p) + (ay * dt);
		set_speed(p, new_vx, new_vy);

		// repultion 
		for (int j = 0; j < n; j++) {
			if (i == j) continue;
			particule voisin = get_particule(environment, j);

			if (distanceve(p, voisin) < r) {
				sumX += get_x(voisin);
				sumY += get_y(voisin);
				nbVoisin++;
			}
		}

		if (nbVoisin > 0) {
			float baryX = sumX / nbVoisin;
			float baryY = sumY / nbVoisin;

			float dirX = get_x(p) - baryX;
			float dirY = get_y(p) - baryY;
			
			if (dirX == 0 && dirY == 0) {
				float angle = uniform(0.0, 2.0 * M_PI);
				set_speed(p, cos(angle), sin(angle));
			} else {
				float norm = sqrtf(dirX * dirX + dirY * dirY);
				set_speed(p, dirX / norm, dirY / norm);
			}
		}
	}
} 
