#include "interface.h"
#include "particule.h"
#include "source.h"
#include "environment.h"
#include "camera.h"
#include "logger.h"

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define M_PI 3.14159265358979323846

user_config get_user_config()
{
	user_config config;

	config.path = "out";

	if (get_env_int("nb_particules", &config.np) != 0)
	{
		print_message("Number of particules: ");
		config.np = get_int();
	}

	if (get_env_float("rayon_particule", &config.rp) != 0)
	{
		print_message("rayon de repousse particules: ");
		config.rp = get_float();
	}

	if (get_env_int("nb_sources", &config.ns) != 0)
	{
		print_message("Number of sources: ");
		config.ns = get_int();
	}

	if (get_env_float("force_sources", &config.is) != 0)
	{
		print_message("Force de repousse sources: ");
		config.is = get_float();
	}

	if (get_env_int("env_width", &config.w) != 0)
	{
		print_message("width: ");
		config.w = get_int();
	}

	if (get_env_int("env_height", &config.h) != 0)
	{
		print_message("height: ");
		config.h = get_int();
	}

	if (get_env_int("env_length", &config.l) != 0)
	{
		print_message("length: ");
		config.l = get_int();
	}

	if (get_env_int("nb_iteration", &config.t) != 0)
	{
		print_message("iterations: ");
		config.t = get_int();
	}

	if (get_env_float("iteration_dt", &config.dt) != 0)
	{
		print_message("dt: ");
		config.dt = get_float();
	}

	config.dt = config.dt / 1000.0;

	if (get_env_int("loi", &config.loi) != 0 || (config.loi != 1 && config.loi != 2))
	{
		print_message("Loi:");
		print_message(" 1) Uniform");
		print_message(" 2) Normal");

		config.loi = get_int();
	}

	if (get_env_bool("print_config"))
	{
		LOG("-------- ENV CONFIG ---------");
		LOG("- np  [ %d ]", config.np);
		LOG("- ns  [ %d ]", config.ns);
		LOG("- rp  [ %f ]", config.rp);
		LOG("- is  [ %f ]", config.is);
		LOG("- w   [ %d ]", config.w);
		LOG("- l   [ %d ]", config.l);
		LOG("- h   [ %d ]", config.h);
		LOG("- t   [ %d ]", config.t);
		LOG("- dt  [ %f ]", config.dt);
		LOG("- loi [ %d ]", config.loi);
		LOG("-----------------------------");
	}

	return config;
}


void print_particule(particule p)
{
	printf("Particule en (%f, %f), vitesse (%f, %f)\n", get_x(p), get_y(p), get_vx(p), get_vy(p));
}

void print_environment(env env)
{
	int n = get_np(env);
	printf("Environnement (%fx%f) avec %d particules, de rayon d'interaction %f\n", get_w(env), get_h(env), n, get_rp(env));
	printf("== Particules de l'environnement ==\n");
	for (int i = 0; i < n; i++)
	{
		print_particule(get_particule(env, i)); // print les infos de toutes les particules de l'env
	}
	printf("\n"); // formatage
}

void print_message(char *msg)
{
	printf("%s\n", msg);
}

int get_env_int(char *name, int *out)
{
	char *value = getenv(name);

	if (value == NULL || *value == '\0')
	{
		return -1;
	}

	char *end;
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

	*out = (int)n;

	return 0;
}

int get_env_float(char *name, float *out)
{
	char *value = getenv(name);

	if (value == NULL || *value == '\0')
	{
		return -1;
	}

	char *end;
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

bool get_env_bool(char *name)
{
	char *value = getenv(name);

	if (value == NULL || *value == '\0' || strcmp(value, "false") == 0 || value[0] == '0')
	{
		return false;
	}

	return true;
}

int get_int()
{
	int n;
	scanf("%d", &n);
	return n;
}

float get_float()
{
	float f;
	scanf("%f", &f);
	return f;
}

void snapshot(env env, char *path, int wp, int hp, camera cam)
{
	FILE *file = fopen(path, "w"); // ouverture du fichier en ecriture
	if (!file)
	{
		perror("snapshot: fopen");
		return;
	}

	int **tab = malloc(hp * sizeof(int *)); // tableau 2D
	for (int i = 0; i < hp; i++)
	{
		tab[i] = calloc(wp, sizeof(int)); // calloc pour avoir des 0 par defaut
	}

	fprintf(file, "P1\n# Image generee\n%d %d\n", wp, hp); // ecriture de l'entete du fichier pbm (LIGNE 1: P1) (LIGNE 2: COMMENTAIRE) (LIGNE 3: LARGEUR HAUTEUR)

	int n = get_np(env);
	for (int i = 0; i < n; i++)
	{
		particule p = get_particule(env, i);
		int px, py;

		// Projection 3D via la camera
		if (camera_project(cam, get_x(p), get_y(p), get_z(p), wp, hp, &px, &py))
		{
			tab[py][px] = 1;
		}
	}

	int ns = get_ns(env);
	for (int i = 0; i < ns; i++)
	{
		source s = get_source(env, i);

		int px, py;

		// Projection 3D via la camera
		if (camera_project(cam, get_source_x(s), get_source_y(s), get_source_z(s), wp, hp, &px, &py))
		{
			tab[py][px] = 1;
		}
	}

	for (int i = 0; i < hp; i++)
	{ // remplit le fichier ligne par ligne (en parcourant par la hauteur)
		for (int j = 0; j < wp; j++)
		{
			fprintf(file, "%d ", tab[i][j]); // %d pour afficher 0 ou 1
		}
		fprintf(file, "\n");
	}

	for (int i = 0; i < hp; i++)
	{
		free(tab[i]); // free chaque ligne
	}
	free(tab); // puis free le tab

	fclose(file);
}

void animate(env env, char *path, int wp, int hp, int t, camera cam, int mouvement)
{
	char filepath[1024];
	float angle_pas = 2.0f * M_PI / (float)t; // pas angulaire pour le cercle

	for (int i = 0; i < t; i++)
	{
		sprintf(filepath, "%s/env-%d.pbm", path, i); // construction path complet (dossier/env-i.pbm)
		snapshot(env, filepath, wp, hp, cam);			 // ecriture de l'image de l'iteration i
		move_particules(env, get_dt(env));

		// Application du mouvement de camera
		switch (mouvement)
		{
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
