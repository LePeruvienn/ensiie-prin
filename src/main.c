#include "interface.h"
#include "environment.h"
#include "distribution.h"
#include "particule.h"
#include "source.h"
#include "camera.h"
#include "logger.h"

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
 *  - \b np : Nombre de particules.
 *  - \b ns : Nombre de sources.
 *  - \b rp : Rayon d'intéraction des particules.
 *  - \b is : Rayon d'intéraction des sources.
 *  - \b w : Largeur de l'environment.
 *  - \b h : Hauteur de l'environment.
 *  - \b t : Nombre d'intérations.
 *  - \b cam_mvt : Type de mouvement de caméra
 *
 */

char* path;

int np;
int ns;
float rp;
float is;
int w;
int l;
int h;
int t;
float dt;
int loi;
int cam_mvt;

/**
 * \brief Récupère les entrée utilisateurs
 */
void get_user_inputs()
{
	if (get_env_int("nb_particules", &np) != 0)
	{
		print_message("Number of particules: ");
		np = get_int();
	}

	if (get_env_float("rayon_particule", &rp) != 0)
	{
		print_message("rayon de repousse particules: ");
		rp = get_float();
	}

	if (get_env_int("nb_sources", &ns) != 0)
	{
		print_message("Number of sources: ");
		ns = get_int();
	}

	if (get_env_float("force_sources", &is) != 0)
	{
		print_message("Force de repousse sources: ");
		is = get_float();
	}

	if (get_env_int("env_width", &w) != 0)
	{
		print_message("width: ");
		w = get_int();
	}

	if (get_env_int("env_height", &h) != 0)
	{
		print_message("height: ");
		h = get_int();
	}

	if (get_env_int("env_length", &l) != 0)
	{
		print_message("length: ");
		l = get_int();
	}

	if (get_env_int("nb_iteration", &t) != 0)
	{
		print_message("iterations: ");
		t = get_int();
	}

	if (get_env_float("iteration_dt", &dt) != 0)
	{
		print_message("dt: ");
		dt = get_float();
	}

	dt = dt / 1000.0;

	if (get_env_int("loi", &loi) != 0 || (loi != 1 && loi != 2))
	{
		print_message("Loi:");
		print_message(" 1) Uniform");
		print_message(" 2) Normal");

		loi = get_int();
	}

	// Choix du mouvement de caméra
	if (get_env_int("cam_mvt", &cam_mvt) != 0 || (cam_mvt < 0 || cam_mvt > 2))
	{
		print_message("Mouvement camera:");
		print_message(" 0) Statique");
		print_message(" 1) Translation");
		print_message(" 2) Cercle autour du centre");

		cam_mvt = get_int();
	}

	if (get_env_bool("print_config"))
	{
		LOG("-------- ENV CONFIG ---------");
		LOG("- np  [ %d ]", np);
		LOG("- ns  [ %d ]", ns);
		LOG("- rp  [ %f ]", rp);
		LOG("- is  [ %f ]", is);
		LOG("- w   [ %d ]", w);
		LOG("- l   [ %d ]", l);
		LOG("- h   [ %d ]", h);
		LOG("- t   [ %d ]", t);
		LOG("- dt  [ %f ]", dt);
		LOG("- loi [ %d ]", loi);
		LOG("- cam [ %d ]", cam_mvt);
		LOG("-----------------------------");
	}
}

/**
 * \brief Initialise la position des particules en fonction de la loi
 */
void set_particles_positions(env e)
{
	for (unsigned int i = 0; i < np; i++)
	{
		particule p = get_particule(e, i);

		float x;
		float y;
		float z;

		float vx = uniform(-1, 1);
		float vy = uniform(-1, 1);
		float vz = uniform(-1, 1);

		switch(loi)
		{
			case 1:
				x = uniform(0, w);
				y = uniform(0, l);
				z = uniform(0, h);
				break;
			case 2:
				x = normal((float) w / 2.0, (float) w / 6.0);
				y = normal((float) l / 2.0, (float) l / 6.0);
				z = normal((float) h / 2.0, (float) h / 6.0);
				break;
		}

		set_position(p, x, y, z);
		set_speed(p, vx, vy, vz);
	}
}

/**
* \brief Initialise la position des sources en fonction de la loi
*/
void set_sources_positions(env e) //ajouté a la tache E.5
{
	for (unsigned int i = 0; i < ns; i++)
	{
		source s = get_source(e, i);

		float x;
		float y;
		float z;

		switch(loi)
		{
			case 1:
				x = uniform(0, w);
				y = uniform(0, w);
				z = uniform(0, l);
				break;
			case 2:
				x = normal((float) w / 2.0, (float) w / 6.0);
				y = normal((float) h / 2.0, (float) h / 6.0);
				z = normal((float) l / 2.0, (float) l / 6.0);
				break;
		}

		set_source_position(s, x, y, z);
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
	env e = create_environment(np, ns, rp, is, w, h, l, dt);

	// Mise en place de la position des particules selon la loi
	set_particles_positions(e);
	set_sources_positions(e);

	// Création de la caméra
	float cx = (float)w / 2.0f;
	float cy = (float)l / 2.0f;
	float cz = (float)h / 2.0f;
	float dist = (w > l ? w : l) * 1.5f; // distance de recul de la caméra

	camera cam = create_camera(cx, cy - dist, cz,
	                           cx, cy, cz,
	                           60.0f);

	animate(e, path, w, h, t, cam, cam_mvt);

	// Terminaison
	free_camera(cam);
	free_environment(e);
}
