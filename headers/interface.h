#ifndef INTERFACE_H
#define INTERFACE_H

#include <stdbool.h>

/**
 * \file interface.h
 * \brief Ensemble de fonctions d'interface
 * 
 * Ce fichier decrit un ensemble de fonctions qui s'occupe de l'affichage des differentes informations, 
 * en texte dans la console ou en image/gif.
 * Seules les fonctions déclarées dans ce fichier sont autorisées à afficher des informations en sortie standard 
 * et a utiliser l'entree standard.
 * Il contient 7 fonctions:
 *  - print_particule(particule p) qui affiche les informations d'une particule
 *  - print_environment(env env) qui affiche les informations d'un environnement
 *  - print_message(char * msg) qui affiche un message
 *  - get_int() qui retourne un entier de l'entree standard
 *  - get_float() qui retourne un float de l'entree standard
 *  - snapshot(env env, char * path, int wp, int hp, camera cam) qui ecrit une image pbm representant l'environnement env vu par la camera cam dans le fichier path
 *  - animate(env env, char * path, int wp, int hp, int t, camera cam, int mouvement) qui ecrit t images pbm representant l'environnement env vu par la camera cam pendant t iterations de deplacement dans le dossier path, avec un mouvement de camera specifie par mouvement
 */

#include "particule.h"
#include "environment.h"
#include "camera.h"

typedef struct user_config
{
	char* path;
	int np;
	int ns;
	float rp;
	float is;
	int w;
	int l;
	int h;
	int loi;

} user_config;

/**
 * \brief Récupère les entrée utilisateurs
 */
user_config get_user_config();

/**
 * \brief Affiche les informations de la particule \a p sur la sortie standard.
 * 
 * \param p Une particule
 */
void print_particule(particule p);

/**
 * \brief Affiche les informations de l'environnement \a env et de ses particules sur la sortie standard.
 * 
 * \param env Un environnement
 */
void print_environment(env env);

/**
 * \brief Affiche la chaine de caractere \a msg sur la sortie standard.
 * 
 * \param msg Une chaine de caractere
 */
void print_message(char * msg);


/**
 * \brief Essaye de récupérer un entier dans la variable d'environnement donner en paramêtre.
 * 
 * \return 0 si la valeur est valide, autre sinon
 */
int get_env_int(char* name, int* out);

/**
 * \brief Essaye de récupérer un flottant dans la variable d'environnement donner en paramêtre.
 * 
 * \return 0 si la valeur est valide, autre sinon
 */
int get_env_float(char* name, float* out);

/**
 * \brief Permet d'interpréter la valeur d'une variable d'environnement comme un booléen
 * 
 * \return faux si la valeur n'est pas vide ou si elle vaut 0 ou 'false', vrai sinon 
 */
bool get_env_bool(char* name);

/**
 * \brief Renvoie un entier provenant de l'entrée standard. 
 * 
 * \return Un entier provenant de l'entrée standard
 */
int get_int();

/**
 * \brief Renvoie un float provenant de l'entrée standard. 
 * 
 * \return Un float provenant de l'entrée standard
 */
float get_float();

/**
 * \brief Ecrit dans le fichier \a path le contenu d'une image pbm de taille \a wp x \a hp représentant l'environnement \a env. 
 * 
 * \param env Un environnement
 * \param path Le chemin relatif ou absolu valide d'une image de type bpm
 * \param wp Un entier representant la largeur de l'image 
 * \param hp Un entier representant la hauteur de l'image
 * \param cam Une caméra 3D
 */
void snapshot(env env, char * path, int wp, int hp, camera cam);

/**
 * \brief Ecrit dans le dossier \a path, \a t fichiers pbm de taille \a wp x \a hp
 * représentant l'environnement \a env pendant \a t itérations de déplacement.
 * Modifié à la tâche E.3 pour intégrer le mouvement de caméra.
 * \details L'image correspondant à l'itération i aura pour nom \a env-i.pbm  
 * \param env Un environnement
 * \param path Le chemin relatif ou absolu valide d'un dossier existant pour y stocker les images pbm
 * \param wp Un entier representant la largeur des images 
 * \param hp Un entier representant la hauteur des images
 * \param t Un entier representant le nombre d'iteration
 * \param cam Une caméra 3D
 * \param mouvement Type de mouvement : CAMERA_STATIQUE, CAMERA_TRANSLATION ou CAMERA_CERCLE
 */
// Obsolète pour le lot_h
// void animate(env env, char * path, int wp, int hp, int t, camera cam, int mouvement);


#endif // INTERFACE_H
