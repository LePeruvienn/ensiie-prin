#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"
#include "particule.h"
#include "environment.h"


void print_particule(particule p) {
	printf("Particule en (%f, %f), vitesse (%f, %f)\n", get_x(p), get_y(p), get_vx(p), get_vy(p));
}

void print_environment(env env) {
	int n = get_n(env);
	printf("Environnement (%fx%f) avec %d particules, de rayon d'interaction %f\n",get_w(env), get_h(env), n, get_r(env));
	printf("== Particules de l'environnement ==\n");
	for (int i = 0; i < n; i++){
		print_particule(get_particule(env, i)); // print les infos de toutes les particules de l'env
	}
	printf("\n"); // formatage
}

void print_message(char * msg){
	printf("%s\n", msg);
}

int get_int(){
	int n;
	scanf("%d", &n);
	return n;
}

float get_float(){
	float f;
	scanf("%f", &f);
	return f;
}

// int snapshot(env env, char * path, int wp, int hp){

// }

// void animate(env env, char * path, int wp, int hp, int t){

// }