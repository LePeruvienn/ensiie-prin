#include "environment.h"
#include "particule.h"
#include "source.h"
#include "distribution.h"
#include "vector.h"

#include <stdlib.h>
#include <math.h>

// Constantes physiques
#define M_PI 3.14159265358979323846
#define K_OBJ       500.0f // Constante d'attraction vers les sources
#define K_FROT        0.8f // Coefficient de frottement
#define K_REP      1500.0f // Constante de répulsion courte portée entre particules
#define MAX_FORCE   400.0f // Plafond de force par interaction (pour éviter les nombres aberrants)
#define EPSILON      0.01f // éviter la division par zéro

struct env_s {
	int np;						// Nb particules
	int ns;						// Nb sources
	float rp;					// Rayon de repultion particules
	float is;					// intensité sources
	float w; 					// Largeur
	float l; 					// Longeur
	float h;					// Hauteur
	float dt;					// Durée d'une iteration
	particule* particules;		// Tableau de pointeurs struct particule
	source* sources;		    // Tableau de pointeurs struct source
};

env create_environment(int np, int ns, float rp, float is, float w, float h, float l, float dt) {
	
	env environment = malloc(sizeof(struct env_s));

	environment->np = np;
	environment->ns = ns;
	environment->rp = rp;
	environment->is = is;
	environment->w = w;
	environment->l = l;
	environment->h = h;
	environment->dt = dt;

	// Malloc pour la list de particules
	environment->particules = malloc(np * sizeof(particule));
	environment->sources = malloc(ns * sizeof(source));

	// Initialisation au centre (w/2,h/2)
	for (int i = 0; i < np; i++) {
		environment->particules[i] = create_particule(
										environment->w/2,
										environment->h/2,
										environment->l/2,
										1,
										0,
										0,
										2);
	}

	for (int i = 0; i < ns; i++) {
		environment->sources[i] = create_source(
										environment->w/2,
										environment->h/2,
										environment->l/2,
										environment->is);
	}

	return environment;
}

void free_environment(env environment)
{
	// Libérer les particules
	for (int i = 0; i < environment->np; i++) {
		free_particule(environment->particules[i]); 
	}

	// Libérer les sources
	for (int i = 0; i < environment->ns; i++) {
		free_source(environment->sources[i]); 
	}

	// Libérer le tableau de particules / sources
	free(environment->particules);
	free(environment->sources);

	// Libérer l'environnement
	free(environment);
}

int get_np(env environment) {
	return environment->np;
}

// Fonction ajouté a la tache E.5
int get_ns(env environment) {
	return environment->ns;
}

float get_rp(env environment) {
	return environment->rp;
} 

// Fonction ajouté a la tache E.5
float get_is(env environment) {
	return environment->is;
} 

particule get_particule(env environment, int i)
{
	return environment->particules[i];
}

// Fonction ajouté a la tache E.5
source get_source(env environment, int i) {
	return environment->sources[i];
}

float get_w(env environment) {
	return environment->w;
}

float get_l(env environment) {
	return environment->l;
}

float get_h(env environment) {
	return environment->h;
}

float get_dt(env environment) {
	return environment->dt;
}

// Fonction ajouté a la tache E.5
float get_somme_forces_x(particule p, env environment)
{
    float x  = get_x(p);
    float r  = get_rp(environment);
    int   n  = get_np(environment);

    float fx = 0.0f;

    for (int j = 0; j < n; j++)
    {
        particule voisin = get_particule(environment, j);

        if (voisin == p) continue;

        float dx = x - get_x(voisin);
        float d  = distance(p, voisin);

        if (d >= r) continue;

        if (d < EPSILON)
        {
            float theta = acosf(uniform(-1, 1));
            float phi = uniform(0.0f, 2.0f * M_PI);

            fx += sinf(theta) * cosf(phi) * MAX_FORCE;
            continue;
        }

        // force de répulsion Loi de Coulomb
        float force = K_REP / (d * d);
        if (force > MAX_FORCE) force = MAX_FORCE; // Plafonnement

        fx += force * (dx / d);
    }

	return fx;
}

// Fonction ajouté a la tache E.5
float get_somme_forces_y(particule p, env environment)
{
    float y  = get_y(p);
    float r  = get_rp(environment);
    int   n  = get_np(environment);

    float fy = 0.0f;

    for (int j = 0; j < n; j++) {

        particule voisin = get_particule(environment, j);

        if (voisin == p) continue; // soi-même

        float dy = y - get_y(voisin);
        float d  = distance(p, voisin);

        if (d >= r) continue;

        // On génère une force de séparation aléatoire no => NaN
        if (d < EPSILON)
        {
            float theta = acosf(uniform(-1, 1));
            float phi = uniform(0.0f, 2.0f * M_PI);

            fy += sinf(theta)  * sinf(phi) * MAX_FORCE;

            continue;
        }

        // force de répulsion Loi de Coulomb
        float force = K_REP / (d * d);
        if (force > MAX_FORCE) force = MAX_FORCE; // Plafonnement

        fy += force * (dy / d);
    }

    return fy;
}

// Fonction ajouté a la tache E.5
float get_somme_forces_z(particule p, env environment)
{

    float z  = get_z(p);
    float r  = get_rp(environment);
    int   n  = get_np(environment);

    float fz = 0.0f;

    for (int j = 0; j < n; j++)
    {

        particule voisin = get_particule(environment, j);

        if (voisin == p) continue; // soi-même

        float dz = z - get_z(voisin);
        float d  = distance(p, voisin);

        if (d >= r) continue;

        // On génère une force de séparation aléatoire no => NaN
        if (d < EPSILON) {

            float theta_cos = uniform(-1.0f, 1.0f);
            fz += theta_cos * MAX_FORCE;;

            continue;
        }

        // force de répulsion Loi de Coulomb
        float force = K_REP / (d * d);
        if (force > MAX_FORCE) force = MAX_FORCE; // Plafonnement

        fz += force * (dz / d);
    }

    return fz;
}

/* 
    Fonction ajouté a la tache E.5
	Attraction des sources (Loi de Coulomb : F = k * i / d²) pour y
	La force attire la particule vers chaque source.
	Elle est plafonnée à MAX_FORCE pour éviter les accélérations infinies
*/
float get_force_source_x(particule p, env environment) {

    float fx = 0.0f;
    int   ns = get_ns(environment);

    for (int j = 0; j < ns; j++) {
        source s = get_source(environment, j);

        float dx = get_source_x(s) - get_x(p);
        float d  = distance_source_particule(s, p);

        if (d < EPSILON) continue;

        float force = K_OBJ * get_intensite(s) / (d * d); // intesite / distance = force
        if (force >  MAX_FORCE) force =  MAX_FORCE;
        if (force < -MAX_FORCE) force = -MAX_FORCE;

        fx += force * (dx / d); // force * direction
    }

    return fx;
}

/* 
    Fonction ajouté a la tache E.5
	Attraction des sources (Loi de Coulomb : F = k * i / d²) pour y
	La force attire la particule vers chaque source.
	Elle est plafonnée à MAX_FORCE pour éviter les accélérations infinies
*/
float get_force_source_y(particule p, env environment) {
    float fy = 0.0f;
    int   ns = get_ns(environment);

    for (int j = 0; j < ns; j++) {
        source s = get_source(environment, j);

        float dy = get_source_y(s) - get_y(p);
        float d  = distance_source_particule(s, p);

        if (d < EPSILON) continue;

        float force = K_OBJ * get_intensite(s) / (d * d); // intesite / distance = force
        if (force >  MAX_FORCE) force =  MAX_FORCE;
        if (force < -MAX_FORCE) force = -MAX_FORCE;

        fy += force * (dy / d); // force * direction
    }

    return fy;
}

// TODO
float get_force_source_z(particule p, env environment) {

    float fz = 0.0f;
    int   ns = get_ns(environment);

    for (int j = 0; j < ns; j++) {

        source s = get_source(environment, j);

        float dz = get_source_z(s) - get_z(p);
		float d  = distance_source_particule(s, p);

        if (d < EPSILON) continue;

        float force = K_OBJ * get_intensite(s) / (d * d); // intesite / distance = force

        if (force >  MAX_FORCE) force =  MAX_FORCE;
        if (force < -MAX_FORCE) force = -MAX_FORCE;

        fz += force * (dz / d); // force * direction
    }

    return fz;
}

// Rebond sur les murs
// Fonction ajouté a la tache E.5
void handle_walls(particule p, float w, float h, float l) {

    float x  = get_x(p);
    float y  = get_y(p);
    float z  = get_z(p);

    float vx = get_vx(p);
    float vy = get_vy(p);
    float vz = get_vz(p);

    if (x < 0 || x > w) {

        vx = -vx;
        x  = (x < 0) ? 0 : w;
        set_position(p, x, y, z);
        set_speed(p, vx, vy, vz);
    }

    if (y < 0 || y > h) {
        vy = -vy;
        y  = (y < 0) ? 0 : h;
        set_position(p, x, y, z);
        set_speed(p, vx, vy, vz);
    }

    if (z < 0 || z > l)
    {
        vz = -vz;
        z = (z < 0) ? 0 : l;
        set_position(p, x, y, z);
        set_speed(p, vx, vy, vz);
    }
}

// Applique l'accélération
// Fonction ajouté a la tache E.5
void apply_acceleration(particule p, env environment) {

    float masse = get_masse(p);
    float dt    = get_dt(environment);

    float vx    = get_vx(p);
    float vy    = get_vy(p);
    float vz    = get_vz(p);

    // Répulsion inter-particules (Coulomb, nulle si d > rp)
    float forceX = get_somme_forces_x(p, environment);
    float forceY = get_somme_forces_y(p, environment);
    float forceZ = get_somme_forces_z(p, environment);

    // Attraction/répulsion des sources
    forceX += get_force_source_x(p, environment);
    forceY += get_force_source_y(p, environment);
    forceZ += get_force_source_z(p, environment);

    // Frottement fluide
    forceX += -K_FROT * vx;
    forceY += -K_FROT * vy;
    forceZ += -K_FROT * vz;

    // update speed
    set_speed(p, vx + (forceX / masse) * dt, 
                 vy + (forceY / masse) * dt,
                 vz + (forceZ / masse) * dt);
}

void move_particules(env environment) {
    int   n  = get_np(environment);
    float w  = get_w(environment);
    float h  = get_h(environment);
    float l  = get_l(environment);
    float dt = get_dt(environment);

    for (int i = 0; i < n; i++) {
        particule p = get_particule(environment, i);
        move(p, dt); // x += vx*dt, y += vy*dt
    }

	for (int i = 0; i < n; i++) {
        particule p = get_particule(environment, i);
        handle_walls(p, w, h, l); // rebond + recalage
    }    

	for (int i = 0; i < n; i++) {
        particule p = get_particule(environment, i);
        apply_acceleration(p, environment); // F_rep + F_src + F_frot → v
    }
}
