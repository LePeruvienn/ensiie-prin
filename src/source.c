#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "source.h"
#include "vector.h"
// Fichier ajouté a la tache E.5


struct source_s {
    vec pos;
    float intensite; // positif = attraction, négatif = répulsion
};

source create_source(float x, float y, float z, float intensite) {

    source s = malloc(sizeof(struct source_s));
    s->pos = create_vec3(x, y, z);
    s->intensite = intensite;
    return s;
}

void free_source(source s) {
    free_vec(s->pos);
    free(s);
}

float get_source_x(source s) {
    return vec_get_x(s->pos);
}

float get_source_y(source s) {
    return vec_get_y(s->pos);
}

float get_source_z(source s) {
    return vec_get_z(s->pos);
}

float get_intensite(source s) {
    return s->intensite;
}

void set_source_position(source s, float x, float y, float z) {
    vec_set_xyz(s->pos, x, y, z);
}

void set_intensite(source s, float intensite) {
    s->intensite = intensite;
}

float distance_source_particule(source s, particule p) {
    return vec_dist(s->pos, get_pos(p));
}
