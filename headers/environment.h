#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "particule.h"

/**
 * \file environment.h
 * \brief Ensemble de fonctions dédiées à la gestion de l’environnement.
 * 
 * Propose des fonctions qui permettront de gérer
 * l'ensemble des particules, leurs déplacements, 
 * leurs intéractions et les intérations entre les
 * particules et les bords.
 *  Il contient 8 fonction et un type env :
 * 
 *  - env type représente un environnement de particules
 *  - create_environment(int n, float w, float h, float r);
 *  - free_environment(env environment);
 *  - get_n(env environment);
 *  - get_particule(env environment, int i);
 *  - get_w(env environment);
 *  - get_h(env environment);
 *  - get_dt(env environment);
 *  - get_r(env environment);
 *  - move_particules(env environment);
 * 
 */

/** 
 * \brief type qui représente un environnement de particules
 */
typedef struct env_s* env;

/** 
 * \brief alloue la mémoire pour un environnement avec n particules, 
 * dont la durée des itérations de déplacement est dt
 * Les particules sont toutes placées au centre de l'environnement 
 * avec une vitesse qui les envoie vers la droite.
 * 
 * \param n nombre de particules
 * \param w longeur de l'environnement
 * \param h hauteur de l'environnement
 * \param r rayon d'interaction entre les particules
 * \param dt durée d'une iteration
 * \return env environnement crée
 */
env create_environment(int n, float w, float h, float r, float dt);

/** 
 * \brief prend en entrée un environnement, libère la mémoire allouée pour le créer
 * 
 * \param environment environement 
 * \return void
 */
void free_environment(env environment);

/** 
 * \brief renvoie un entier égal au nombre de particules dans l'environnement. 
 * 
 * \param environment environement 
 * \return nombre de particules 
 */
int get_n(env environment);

/** 
 * \brief renvoie la i-ieme particule de environnement.
 * 
 * \param environment environnement
 * \param i i-ieme particule 
 * \return particule 
 */
particule get_particule(env environment, int i);

/** 
 * \brief renvoie un float égal à la largeur de l'environnement
 * 
 * \param environment environement 
 * \return largeur de l'environnement 
 */
float get_w(env environment);

/** 
 * \brief renvoie un float égal à la hauteur de l'environnement
 * 
 * \param environment environement 
 * \return hauteur de l'environnement 
 */
float get_h(env environment);

/** 
 * \brief renvoie un float égal à la durée des itérations de déplacement des particules.
 * 
 * \param environment environement 
 * \return float 
 */
float get_dt(env environment);

/** 
 * \brief renvoie un float égal au rayon d'intéraction des particules. 
 * 
 * \param environment environement 
 * \return float 
 */
float get_r(env environment); 

/** 
 * \brief effectue une itération de déplacement sur l'environement.
 * 
 * \param environment environement 
 * \return void 
 */
void move_particules(env environment); 

#endif
