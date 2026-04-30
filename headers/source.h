#ifndef SOURCE_H
#define SOURCE_H
//Fichier ajouté a la tache E.5

#include "particule.h"

/**
 * \file source.h
 * \brief Ensemble de fonctions dédiées à la gestion des sources.
 *
 * Une source est un point de l'environnement exerçant une force
 * d'attraction ou de répulsion sur les particules selon son intensité
 * (positive = attraction, négative = répulsion).
 * Il contient les fonctions et le type source suivants :
 *
 *  - source                      type représentant une source
 *  - create_source               alloue et initialise une source
 *  - free_source                 libère la mémoire allouée
 *  - get_source_x                coordonnée x de la source
 *  - get_source_y                coordonnée y de la source
 *  - get_intensite               intensité de la source
 *  - set_source_position         modifie la position de la source
 *  - set_intensite               modifie l'intensité de la source
 *  - distance_source_particule   distance entre la source et une particule
 */

/**
 * \brief type qui représente une source ponctuelle
 */
typedef struct source_s* source;

/**
 * \brief alloue la mémoire pour une source et l'initialise.
 *
 * \param x         coordonnée x de la source
 * \param y         coordonnée y de la source
 * \param y         coordonnée z de la source
 * \param intensite intensité de la source (positif = attraction, négatif = répulsion)
 * \return          source créée
 */
source create_source(float x, float y, float z, float intensite);

/**
 * \brief libère la mémoire allouée pour une source.
 *
 * \param s source
 */
void free_source(source s);

/**
 * \brief renvoie la coordonnée x de la source.
 *
 * \param s source
 * \return  coordonnée x
 */
float get_source_x(source s);

/**
 * \brief renvoie la coordonnée y de la source.
 *
 * \param s source
 * \return  coordonnée y
 */
float get_source_y(source s);

/**
 * \brief renvoie la coordonnée z de la source.
 *
 * \param s source
 * \return  coordonnée z
 */
float get_source_z(source s);

/**
 * \brief renvoie l'intensité de la source.
 *
 * \param s source
 * \return  intensité
 */
float get_intensite(source s);

/**
 * \brief modifie la position de la source.
 *
 * \param s source
 * \param x nouvelle coordonnée x
 * \param y nouvelle coordonnée y
 * \param z nouvelle coordonnée z
 */
void set_source_position(source s, float x, float y, float z);

/**
 * \brief modifie l'intensité de la source.
 *
 * \param s         source
 * \param intensite nouvelle intensité
 */
void set_intensite(source s, float intensite);

/**
 * \brief calcule la distance euclidienne entre une source et une particule.
 *
 * \param s source
 * \param p particule
 * \return  distance entre s et p
 */
float distance_source_particule(source s, particule p);

#endif
