#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "source.h"
// Fichier ajouté a la tache E.5


struct source_s {
    float x;
    float y;
    float intensite; // positif = attraction, négatif = répulsion
};

source create_source(float x, float y, float intensite) {
    source s = malloc(sizeof(struct source_s));
    s->x = x;
    s->y = y;
    s->intensite = intensite;
    return s;
}

void free_source(source s) {
    free(s);
}

float get_source_x(source s) {
    return s->x;
}

float get_source_y(source s) {
    return s->y;
}

float get_intensite(source s) {
    return s->intensite;
}

void set_source_position(source s, float x, float y) {
    s->x = x;
    s->y = y;
}

void set_intensite(source s, float intensite) {
    s->intensite = intensite;
}

float distance_source_particule(source s, particule p) {
    return sqrt(pow(get_x(p) - s->x, 2) + pow(get_y(p) - s->y, 2));
}