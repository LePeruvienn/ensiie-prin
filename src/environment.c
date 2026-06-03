#include "environment.h"
#include "particule.h"
#include "source.h"
#include "distribution.h"
#include "gui.h"
#include "logger.h"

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
    int np_max;                 // capacité allouée particules
	int ns;						// Nb sources
    int ns_max;                 // capacité allouée sources
	float rp;					// Rayon de repultion particules
	float is;					// intensité sources
	float w; 					// Largeur
	float l; 					// Longeur
	float h;					// Hauteur
	float dt;					// Durée d'une iteration
    int loi;
	particule* particules;		// Tableau de pointeurs struct particule
	source* sources;		    // Tableau de pointeurs struct source
};

env create_environment(int np, int ns, float rp, float is, float w, float h, float l, float dt, int loi) {
	
	env environment = malloc(sizeof(struct env_s));

	environment->np = np;
    environment->np_max = np > 0 ? np : 1;
	environment->ns = ns;
    environment->ns_max = ns > 0 ? ns : 1;
	environment->rp = rp;
	environment->is = is;
	environment->w = w;
	environment->l = l;
	environment->h = h;
    environment->loi = loi;
	environment->dt = dt;

	// Malloc pour la list de particules
	environment->particules = malloc(environment->np_max * sizeof(particule));
	environment->sources = malloc(environment->ns_max * sizeof(source));

	// Initialisation au centre (w/2,h/2)
	for (int i = 0; i < np; i++) {
		environment->particules[i] = create_particule(
										environment->w/2,
										environment->h/2,
										environment->l/2,
										1,
										0,
										0,
										uniform(g_gui_config.mass_min, g_gui_config.mass_max));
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
	Attraction des sources (Loi de Coulomb : F = k * i / d²) pour x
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

        float force = K_OBJ * environment->is / (d * d); // intesite / distance = force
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

        float force = K_OBJ * environment->is / (d * d); // intesite / distance = force
        if (force >  MAX_FORCE) force =  MAX_FORCE;
        if (force < -MAX_FORCE) force = -MAX_FORCE;

        fy += force * (dy / d); // force * direction
    }

    return fy;
}

float get_force_source_z(particule p, env environment) {

    float fz = 0.0f;
    int   ns = get_ns(environment);

    for (int j = 0; j < ns; j++) {

        source s = get_source(environment, j);

        float dz = get_source_z(s) - get_z(p);
		float d  = distance_source_particule(s, p);

        if (d < EPSILON) continue;

        float force = K_OBJ * environment->is / (d * d); // intesite / distance = force

        if (force >  MAX_FORCE) force =  MAX_FORCE;
        if (force < -MAX_FORCE) force = -MAX_FORCE;

        fz += force * (dz / d); // force * direction
    }

    return fz;
}

// Rebond sur les murs
// Fonction ajouté a la tache E.5
void handle_walls(particule p, float w, float h, float l) {
    float x = get_x(p), y = get_y(p), z = get_z(p);
    float vx = get_vx(p), vy = get_vy(p), vz = get_vz(p);

    if (x < 0) { 
		x = -x;
		vx = -vx;
	}
    if (x > w) {
		x = 2*w - x;
		vx = -vx;
	}
    if (y < 0) {
		y = -y;
		vy = -vy;
	}
    if (y > h) {
		y = 2*h - y;
		vy = -vy;
	}
    if (z < 0) {
		z = -z;
		vz = -vz; 
	}
    if (z > l) {
		z = 2*l - z;
		vz = -vz;
	}

    set_position(p, x, y, z);
    set_speed(p, vx, vy, vz);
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

void move_particules(env environment, float _dt) {

    if (g_gui_config.is_paused) {
        return;
    }

    int   n  = get_np(environment);
    float w  = get_w(environment);
    float h  = get_h(environment);
    float l  = get_l(environment);
    float dt = _dt * g_gui_config.time_factor;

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

void add_particule(env environment)
{
    if (environment->np >= environment->np_max)
    {
        int new_size = environment->np_max * 2;

        particule* tmp = realloc(
            environment->particules,
            new_size * sizeof(particule)
        );

        if (tmp == NULL)
            return;

        environment->particules = tmp;
        environment->np_max = new_size;
    }

    float masse = uniform(g_gui_config.mass_min, g_gui_config.mass_max);
	float x;
	float y;
	float z;

	switch (environment->loi)
	{
	case 1:
		x = uniform(0, environment->w);
		y = uniform(0, environment->h);
		z = uniform(0, environment->l);
		break;
	case 2:
		x = normal((float)environment->w / 2.0, (float)environment->w / 6.0);
		y = normal((float)environment->h / 2.0, (float)environment->h / 6.0);
		z = normal((float)environment->l / 2.0, (float)environment->l / 6.0);
		break;

	default:
		LOG_ERROR("Couldnt find law of ID : %d", environment->loi);
		break;
	}

    environment->particules[environment->np++] = create_particule(
				x,
				y,
				z,
				1,
				0,
				0,
				masse);
}

void add_source(env environment)
{
    if (environment->ns >= environment->ns_max)
    {
        int new_size = environment->ns_max * 2;

        source* tmp = realloc(
            environment->sources,
            new_size * sizeof(source)
        );

        if (tmp == NULL)
            return;

        environment->sources = tmp;
        environment->ns_max = new_size;
    }

    environment->sources[environment->ns++] = create_source(
                                                        uniform(0.0, environment->w),
                                                        uniform(0.0, environment->h),
                                                        uniform(0.0, environment->l),
                                                        environment->is);
}

void delete_random_particule(env environment)
{
    // S'il n'y a pas de particule, on ne fait rien
    if (environment->np <= 0)
        return;

    // Génération d'un index aléatoire valide entre 0 et np - 1
    int index = (int)uniform(0.0, (float)environment->np);
    if (index >= environment->np) index = environment->np - 1; // Sécurité arrondi

    // Libération de la particule
    free_particule(environment->particules[index]);

    // Décalage pour combler le vide
    for (int i = index; i < environment->np - 1; i++) {
        environment->particules[i] = environment->particules[i + 1];
    }

    environment->np--;
}

void delete_random_source(env environment)
{
    // S'il n'y a pas de source, on ne fait rien
    if (environment->ns <= 0)
        return;

    // Génération d'un index aléatoire valide entre 0 et ns - 1
    int index = (int)uniform(0.0, (float)environment->ns);
    if (index >= environment->ns) index = environment->ns - 1; // Sécurité arrondi

    // Libération de la source
    free_source(environment->sources[index]);

    // Décalage pour combler le vide
    for (int i = index; i < environment->ns - 1; i++) {
        environment->sources[i] = environment->sources[i + 1];
    }

    environment->ns--;
}

void set_particles_positions(env e)
{
    for (int i = 0; i < e->np; i++)
    {
        particule p = get_particule(e, i);

        float x;
        float y;
        float z;

        float vx = uniform(-1, 1);
        float vy = uniform(-1, 1);
        float vz = uniform(-1, 1);

        switch (e->loi)
        {
        case 1:
            x = uniform(0, e->w);
            y = uniform(0, e->h);
            z = uniform(0, e->l);
            break;
        case 2:
            x = normal((float)e->w / 2.0, (float)e->w / 6.0);
            y = normal((float)e->h / 2.0, (float)e->h / 6.0);
            z = normal((float)e->l / 2.0, (float)e->l / 6.0);
            break;

        default:
            LOG_ERROR("Couldnt find law of ID : %d", e->loi);
            break;
        }

        set_position(p, x, y, z);
        set_speed(p, vx, vy, vz);
    }
}

void set_sources_positions(env e) //ajouté a la tache E.5
{
    for (int i = 0; i < e->ns; i++)
    {
        source s = get_source(e, i);

        float x;
        float y;
        float z;

        switch (e->loi)
        {
        case 1:
            x = uniform(0, e->w);
            y = uniform(0, e->h);
            z = uniform(0, e->l);
            break;
        case 2:
            x = normal((float)e->w / 2.0, (float)e->w / 6.0);
            y = normal((float)e->h / 2.0, (float)e->h / 6.0);
            z = normal((float)e->l / 2.0, (float)e->l / 6.0);
            break;

        default:
            LOG_ERROR("Couldnt find law of ID : %d", e->loi);
            break;
        }

        set_source_position(s, x, y, z);
    }
}

void update_rp(env environment) {
    environment->rp = g_gui_config.rp;
}

void update_is(env environment) {
    environment->is = g_gui_config.is;
}

void update_w(env environment) {
    environment->w = g_gui_config.env_w;
}

void update_h(env environment) {
    environment->h = g_gui_config.env_h;
}

void update_l(env environment) {
    environment->l = g_gui_config.env_l;
}

void update_loi(env environment) {
    environment->loi = g_gui_config.distribution_type + 1;
}
