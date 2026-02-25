#include "environment.h"
#include "particule.h"
#include <stdlib.h>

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
										0);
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

void move_particules(env environment) {

	// Pour chaque particule
	for (int i = 0; i < environment->n; i++) {
		move(environment->particules[i], environment->dt);
	}
} 

