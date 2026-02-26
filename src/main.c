#include "interface.h"
#include "environment.h"
#include <stdlib.h>

/**
 * \file main.c
 * \brief Gère l'articulation centrale du logiciel.
 *
 * Il se compose en 4 étapes :
 *
 *  - Vérifications des arguments.
 *  - Récupérations des entrée utilisateurs.
 *  - Lancement du logiciel.
 *  - Terminaison du logiciel.
 *
 *  Il possède trois variable global :
 *
 *  - \b path : Chemin vers le fichier de sortie.
 *  - \b n : Nombre de particules.
 *  - \b w : Largeur de l'environment.
 *  - \b h : Hauteur de l'environment.
 *  - \b r : Rayon d'intéraction des particules.
 *  - \b t : Nombre d'intérations.
 *
 */

/*
 * \brief test
 */
char* path;

int n;
int w;
int h;
float r;
int t;
float dt;

/**
 * \brief Récupère les entrée utilisateurs
 */
void get_user_inputs()
{
	print_message("N: ");
	n = get_int();

	print_message("width: ");
	w = get_int();

	print_message("height: ");
	h = get_int();

	print_message("radius: ");
	r = get_float();

	print_message("iterations: ");
	t = get_int();

	print_message("dt: ");
	dt = get_int();
}

int main(int argc, char** argv)
{
	print_message(" --- PRIN GROUPE 1 --- ");

	// Vérifications de l'argument
	if (argc < 2)
	{
		print_message("Error: You must enter a file path.");
		return EXIT_FAILURE;
	}

	path = argv[1];

	// Récupérations des entrée utilisateurs
	get_user_inputs();

	// Lancement du logiciel
	env e = create_environment(n, w, h, r, dt);

	animate(e, path, w, h, t);

	// Terminaison
	free_environment(e);
}
