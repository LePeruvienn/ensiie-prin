#ifndef RENDERER_H
#define RENDERER_H

#include "environment.h"
#include "camera.h"

/**
 * \file renderer.h
 * \brief Interace principal gérant le rendu de la scène 3D.
 *
 * Interface permettant le rendu 3D de la scène avec son environnement.
 */

/** 
* \brief Initilaise les le moteur de rendu 3D
*/
void init_renderer();

/** 
* \brief Remet tout les pixel du frame buffer à une couleur gris foncé
*/
void clear_screen();

/** 
* \brief Génère une image 3D dans la fenêtre
* de l'envrionnement en paramêtre à partir des données de la caméra
*
* \param e envrionnement à afficher
* \param c données de la caméra
*/
void render(env e, camera c);

/** 
* \brief Libère la mémoire alloué à l'intilisation du moteur de rendu
*/
void shutdown_renderer();

#endif // RENDERER_H
