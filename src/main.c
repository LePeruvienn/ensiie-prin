#include "interface.h"
#include "environment.h"
#include "distribution.h"
#include "particule.h"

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

char* path;

int n;
int w;
int h;
float r;
int t;
float dt;
int loi;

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

	print_message("Loi:");
	print_message(" 1) Uniform");
	print_message(" 2) Normal");

	loi = get_int();
	while(loi < 0 && loi > 2)
	{
		print_message("Veuillez entrez un nombre entre 1 et 2 compris.");
		loi = get_int();
	}
}

/**
 * \brief Initialise la position des particules en fonction de la loi
 */
void set_particles_positions(env e)
{
	for (unsigned int i = 0; i < n; i++)
	{
		particule p = get_particule(e, i);

		float x;
		float y;

		float vx = uniform(0, 1);
		float vy = uniform(0, 1);

		switch(loi)
		{
			case 1:
				x = uniform(0, w);
				y = uniform(0, w);
				break;
			case 2:
				x = normal((float) w / 2, w / 6);
				y = normal((float) h / 2, h / 6);
				break;
		}

		set_position(p, x, y);
		set_speed(p, vx, vy);
	}
}

int main(int argc, char** argv)
{
	print_message(" --- PRIN GROUPE 1 --- ");

	// Par défault le dossier de sortie est out/
	if (argc < 2)
	{
		path = "out";
	}
	else
	{
		path = argv[1];
	}

	// Récupérations des entrée utilisateurs
	get_user_inputs();

	// Lancement du logiciel
	env e = create_environment(n, w, h, r, dt);

	// Mise en place de la position des particules selon la loi
	set_particles_positions(e);

	animate(e, path, w, h, t);

	// Terminaison
	free_environment(e);
}
