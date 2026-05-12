#include "interface.h"
#include "particule.h"
#include "source.h"
#include "environment.h"
#include "camera.h"
#include <math.h>

#define M_PI 3.14159265358979323846

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

void print_particule(particule p) {
	printf("Particule en (%f, %f), vitesse (%f, %f)\n", get_x(p), get_y(p), get_vx(p), get_vy(p));
}

void print_environment(env env) {
	int n = get_np(env);
	printf("Environnement (%fx%f) avec %d particules, de rayon d'interaction %f\n",get_w(env), get_h(env), n, get_rp(env));
	printf("== Particules de l'environnement ==\n");
	for (int i = 0; i < n; i++){
		print_particule(get_particule(env, i)); // print les infos de toutes les particules de l'env
	}
	printf("\n"); // formatage
}

void print_message(char * msg){
	printf("%s\n", msg);
}

int get_env_int(char* name, int* out)
{
	char* value = getenv(name);

	if (value == NULL || *value == '\0')
	{
		return -1;
	}

	char* end;
	errno = 0;

	long n = strtol(value, &end, 10);

	if (end == value || *end != '\0') 
	{
		return -2;
	}

	if (errno == ERANGE)
	{
		return -3;
	}

	*out = (int) n;

	return 0;
}

int get_env_float(char* name, float* out)
{
	char* value = getenv(name);

	if (value == NULL || *value == '\0')
	{
		return -1;
	}

	char* end;
	errno = 0;

	float f = strtof(value, &end);

	if (end == value || *end != '\0') 
	{
		return -2;
	}

	if (errno == ERANGE)
	{
		return -3;
	}

	*out = f;

	return 0;
}

bool get_env_bool(char* name)
{
	char* value = getenv(name);

	if (value == NULL || *value == '\0' || strcmp(value, "false") == 0 || value[0] == '0')
	{
		return false;
	}

	return true;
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

void snapshot(env env, char * path, int wp, int hp){
	FILE *file = fopen(path, "w"); // ouverture du fichier en ecriture
	if (!file) {
		perror("snapshot: fopen");
		return;
	}
	
	int **tab = malloc(hp * sizeof(int*));       // tableau 2D
	for (int i = 0; i < hp; i++) {
		tab[i] = calloc(wp, sizeof(int));         // calloc pour avoir des 0 par defaut 
	}

	fprintf(file, "P1\n# Image generee\n%d %d\n", wp, hp);     // ecriture de l'entete du fichier pbm (LIGNE 1: P1) (LIGNE 2: COMMENTAIRE) (LIGNE 3: LARGEUR HAUTEUR) 

	int n = get_np(env);
    float w_env = get_w(env);
    float h_env = get_h(env);
	for (int i = 0; i < n; i++){
		particule p = get_particule(env, i);
		int x = (int)((get_x(p) / w_env) * (wp - 1));	// normalisation des coordonnees (car dim env != dim img)
		int y = (int)((get_y(p) / h_env) * (hp - 1));	

		if (x < 0) x = 0;
        if (x >= wp) x = wp - 1;		// securite supplementaire si arrondi bizarre des floats
		if (y < 0) y = 0;
        if (y >= hp) y = hp - 1;

		tab[y][x] = 1;        // inversion x y car tab construit par la hauteur
	}

	// ajout des sources dans le display ajout a la tache E
	int ns = get_ns(env);
	for (int i = 0; i < ns; i++){
		source s = get_source(env, i);

		int x = (int)((get_source_x(s) / w_env) * (wp - 1));
		int y = (int)((get_source_y(s) / h_env) * (hp - 1));

		if (x < 0) x = 0;
		if (x >= wp) x = wp - 1;
		if (y < 0) y = 0;
		if (y >= hp) y = hp - 1;

		tab[y][x] = 1; // ou 2 si tu veux les distinguer
	}
	
	for (int i = 0; i < hp; i++){   		// remplit le fichier ligne par ligne (en parcourant par la hauteur) 
		for (int j = 0; j < wp; j++){		
			fprintf(file, "%d ", tab[i][j]);  // %d pour afficher 0 ou 1
		}
		fprintf(file, "\n");
	}

    for (int i = 0; i < hp; i++) {
        free(tab[i]);  // free chaque ligne
    }
    free(tab);         // puis free le tab

    fclose(file);
}

void animate(env env, char * path, int wp, int hp, int t, camera cam, int mouvement){
    char filepath[1024];
    float angle_pas = 2.0f * M_PI / (float)t; // pas angulaire pour le cercle

    for (int i = 0; i < t; i++){
        sprintf(filepath, "%s/env-%d.pbm", path, i);	// construction path complet (dossier/env-i.pbm)
        snapshot(env, filepath, wp, hp);	 // ecriture de l'image de l'iteration i
        move_particules(env); 

        // Application du mouvement de camera
        switch (mouvement) {
            case CAMERA_TRANSLATION:
                camera_translate(cam, get_w(env) / (float)t, 0, 0);
                break;
            case CAMERA_CERCLE:
                camera_orbiter(cam, angle_pas);
                break;
            default: // CAMERA_STATIQUE
                break;
        }
    }
}
