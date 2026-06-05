#ifndef BATCHER_H
#define BATCHER_H

#include "geometry.h"
#include "particule.h"
#include "source.h"
#include "shader.h"

#include "glad/glad.h"

/**
 * \file batcher.h
 * \brief Structure d'un système de rendu instancié afin de limité le nombre d'appel GPU.
 *
 * Ce fichier décrit un système de rendu OpenGL instancié.
 * Il permet de regrouper des élément de rendu qui on le même shader
 * et geometry afin de déssiner plusieurs élément en faisant 1 seul appel GPU.
 *
 * Ce système est utisé pour le rendu 3D des particules et des sources.
 */

/**
* \brief Type représentant un système de rendu instancié
* \attention Type opaque d'un pointeur vers struct batcher
*/
typedef struct batcher* batcher;

/**
* \brief Type représentant une instance à visualiser lors du rendu
*/
typedef struct batch_instance batch_instance;

/** 
* \brief Fonction qui créer un système de rendu instancié pour une géométrie et un shader donné
* \attention Alloue de la mémoire à libérer
* \param g géométrie commune
* \param program shader commun à toutes les instances
* \param masse masse de la particule
* \return batcher alloué
*/
batcher create_batcher(geometry g, shader program);

/** 
* \brief Libère l'espace mémoire du batcher en paramêtre
*
* \param b batcher
*/
void free_batcher(batcher b);

/** 
* \brief Début un rendu instancier avec le batcher en paramêtre
*
* \param b batcher
*/
void begin_batch(batcher b);

/** 
* \brief Ajout la particule en paramêtre à la listes des élément à déssiner
* \attention \a begin_batch est nécessaire avant l'appel de cette fonction
* \param b batcher
* \param p particule à ajouter
*/
void batch_particule(batcher b, particule p);

/** 
* \brief Ajout la source en paramêtre à la listes des élément à déssiner
* \attention \a begin_batch est nécessaire avant l'appel de cette fonction
* \param b batcher
* \param s source à ajouter
*/
void batch_source(batcher b, source s);

/** 
* \brief Lie les élément du batcher au GPU afin de préparer un appel GPU
* \param b batcher
*/
void batch_bind(batcher b);

/** 
* \brief Fait un appel GPU pour désinnners les intances du batchers
* \param b batcher
*/
void batch_draw(batcher b);

/** 
* \brief Dé-lie les élément du batcher au GPU
* \param b batcher
*/
void batch_unbind(batcher b);

/** 
* \brief Fait le travail nécessaire pour déssiner toutes les instance du batcher
* \brief Effectue un \a batch_bind puis \a batch_draw d'un seul coup
* \param b batcher
*/
void flush_batch(batcher b);

/** 
* \brief Retourn le shader acutuelle du batcher
* \param b batcher
* \return shader du batcher
*/
shader get_batcher_shader(batcher b);

#endif // BATCHER_H
