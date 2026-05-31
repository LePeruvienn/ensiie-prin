#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "particule.h"
#include "source.h"

/**
 * \file environment.h
 * \brief Ensemble de fonctions dédiées à la gestion de l’environnement.
 * 
 * Propose des fonctions qui permettront de gérer
 * l'ensemble des particules, leurs déplacements, 
 * leurs intéractions et les intérations entre les
 * particules et les bords.
 *  Il contient les fonction et type env :
 * 
 *  - env                  type représentant un environnement de particules
 *  - create_environment   alloue et initialise un environnement
 *  - free_environment     libère la mémoire allouée
 *  - get_np               nombre de particules
 *  - get_rp               rayon de répulsion inter-particules

 *  - get_particule        i-ième particule
 *  - get_w                largeur de l'environnement
 *  - get_h                hauteur de l'environnement
 *  - get_dt               durée d'une itération
 * Fonction ajouté a la tache E.5
 *  - get_ns               nombre de sources
 *  - get_is               intensité des sources
 *  - get_source           i-ième source
 *  - get_somme_forces_x   somme des forces inter-particules selon x
 *  - get_somme_forces_y   somme des forces inter-particules selon y
 *  - get_force_source_x   attraction des sources selon x
 *  - get_force_source_y   attraction des sources selon y
 *  - handle_walls         rebond et recalage sur les bords
 *  - apply_acceleration   applique toutes les forces sur la vitesse
 *  - move_particules      itération de déplacement complète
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
 * \param np nombre de particules
 * \param ns nombre de sources
 * \param rp rayon de répulsion inter-particules
 * \param is intensité des sources
 * \param w  largeur de l'environnement
 * \param l  longeur de l'environnement
 * \param h  hauteur de l'environnement
 * \param dt durée d'une itération
 * \return   environnement créé
 */
env create_environment(int np, int ns, float rp, float is, float w, float h, float l, float dt, int loi);
 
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
int get_np(env environment);

/** 
 * \brief renvoie un entier égal au nombre de sources dans l'environnement. 
 * 
 * \param environment environement 
 * \return nombre de sources 
 */
int get_ns(env environment);

/** 
 * \brief renvoie un float égal au rayon d'intéraction des particules. 
 * 
 * \param environment environement 
 * \return float 
 */
float get_rp(env environment);

/** 
 * \brief renvoie un float égal a l'intensité  des sources. 
 * 
 * \param environment environement 
 * \return float 
 */
float get_is(env environment);

/** 
 * \brief renvoie la i-ieme particule de environnement.
 * 
 * \param environment environnement
 * \param i i-ieme particule 
 * \return particule 
 */
particule get_particule(env environment, int i);

/** 
 * \brief renvoie la i-ieme sources de environnement.
 * 
 * \param environment environnement
 * \param i i-ieme source 
 * \return particule 
 */
source get_source(env environment, int i);

/** 
 * \brief renvoie un float égal à la largeur de l'environnement
 * 
 * \param environment environement 
 * \return largeur de l'environnement 
 */
float get_w(env environment);

/** 
 * \brief renvoie un float égal à la longeur de l'environnement
 * 
 * \param environment environement 
 * \return longeur de l'environnement 
 */
float get_l(env environment);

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
 * \brief calcule la somme des forces de répulsion inter-particules selon l'axe x pour la particule p
 * 
 * \param p particule
 * \param environment environnement
 * \return composante x de la force résultante
 */
float get_somme_forces_x(particule p, env environment);
 
/** 
 * \brief calcule la somme des forces de répulsion inter-particules selon l'axe y pour la particule p
 * 
 * \param p particule
 * \param environment environnement
 * \return composante y de la force résultante
 */
float get_somme_forces_y(particule p, env environment);

/** 
 * \brief calcule la somme des forces de répulsion inter-particules selon l'axe z pour la particule p
 * 
 * \param p particule
 * \param environment environnement
 * \return composante y de la force résultante
 */
float get_somme_forces_z(particule p, env environment);

/** 
 * \brief calcule la force d'attraction exercée par les sources sur p selon l'axe x
 * (loi de Coulomb, plafonnée à MAX_FORCE).
 * 
 * \param p particule
 * \param environment environnement
 * \return composante x de la force des sources
 */
float get_force_source_x(particule p, env environment);

/** 
 * \brief calcule la force d'attraction exercée par les sources sur p selon l'axe y
 * (loi de Coulomb, plafonnée à MAX_FORCE).
 * 
 * \param p particule
 * \param environment environnement
 * \return composante y de la force des sources
 */
float get_force_source_y(particule p, env environment);

/** 
 * \brief calcule la force d'attraction exercée par les sources sur p selon l'axe z
 * (loi de Coulomb, plafonnée à MAX_FORCE).
 * 
 * \param p particule
 * \param environment environnement
 * \return composante y de la force des sources
 */
float get_force_source_z(particule p, env environment);

/** 
 * \brief gère les rebonds de p sur les bords de l'environnement :
 * inverse la composante de vitesse concernée et recale la position.
 * 
 * \param p particule
 * \param w largeur de l'environnement
 * \param h hauteur de l'environnement
 */
void handle_walls(particule p, float w, float h, float l);

/** 
 * \brief applique toutes les forces (répulsion inter-particules, attraction des sources,
 * frottement fluide) et met à jour la vitesse de p.
 * 
 * \param p particule
 * \param environment environnement
 */
void apply_acceleration(particule p, env environment);

/** 
 * \brief effectue une itération de déplacement sur l'environement.
 * déplace chaque particule, gère les rebonds, puis applique les forces.
 * \param environment environement 
 * \return void 
 */
void move_particules(env environment, float dt);

/**
 * \brief Ajoute une nouvelle particule au centre de l'environnement.
 * Augmente la capacité maximale si nécessaire.
 * \param environment environement 
 * \return void 
 */
void add_particule(env environment);

/**
 * \brief Ajoute une nouvelle source au centre de l'environnement.
 * Augmente la capacité maximale si nécessaire.
 * \param environment environement 
 * \return void 
 */
void add_source(env environment);

/**
 * \brief Sélectionne une particule au hasard, libère sa mémoire
 * et réorganise le tableau.
 * \param environment environement 
 * \return void 
 */
void delete_random_particule(env environment);

/**
 * \brief Sélectionne une source au hasard, libère sa mémoire
 * et réorganise le tableau.
 * \param environment environement 
 * \return void 
 */
void delete_random_source(env environment);


/**
 * \brief Initialise la position des particules en fonction de la loi
 * \param environment environement 
 * \return void 
 */
void set_particles_positions(env environment);

/**
* \brief Initialise la position des sources en fonction de la loi
 * \param environment environement 
 * \return void 
*/
void set_sources_positions(env environment);

/**
 * @brief Met à jour le rayon de répulsion à partir de la configuration GUI
 * \param environment environement 
 * \return void 
 */
void update_rp(env environment);

/**
 * @brief Met à jour l'intensité des sources à partir de la configuration GUI
 * \param environment environement 
 * \return void 
 */
void update_is(env environment);

/**
 * @brief Met à jour la largeur (w) de l'environnement depuis la GUI
 * \param environment environement 
 * \return void 
 */
void update_w(env environment);

/**
 * @brief Met à jour la hauteur (h) de l'environnement depuis la GUI
 * \param environment environement 
 * \return void 
 */
void update_h(env environment);

/**
 * @brief Met à jour la longueur (l) de l'environnement depuis la GUI
 * \param environment environement 
 * \return void 
 */
void update_l(env environment);

#endif
