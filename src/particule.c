#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <particule.h>

struct particule_s {
    float x;
    float y;
    float vx;
    float vy;
	float masse; // pour a = F/m
};


particule create_particule(float x,	float y, float vx, float vy, float masse) {
    particule p = malloc(sizeof(struct particule_s)); // Alloue assez d'espace pour une particule
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->masse = masse;

    return p;
}

void free_particule(particule p) {
    free(p);
}

float distanceve(particule p1, particule p2) { // Formule de la distance entre deux points
    return sqrt(pow(((p2->x)-(p1->x)),2)+pow(((p2->y)-(p1->y)),2)); 
}

void move(particule p, float dt) { // Ajoute à la position le produit entre le temps et la vitesse de la particule
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

float get_x(particule p) {
    return p->x;
}

float get_y(particule p) {
    return p->y;
}

float get_vx(particule p) {
    return p->vx;
}

float get_vy(particule p) {
    return p->vy;
}

float get_masse(particule p){
    return p->masse;
}

void set_position(particule p, float x, float y) {
    p->x = x;
    p->y = y;
}

void set_speed(particule p, float x, float y) {
    p->vx = x;
    p->vy = y;
}