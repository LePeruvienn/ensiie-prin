#ifndef INPUT_H
#define INPUT_H

/**
 * \file input.h
 * \brief Abstraction de la gestion des entrées utilisateur.
 *
 * Ce fichier décrit une interface sémantique pour récupérer l'état des 
 * actions du joueur. Cela permet de séparer la logique de jeu 
 * de la bibliothèque de fenêtrage utilisée en arrière-plan.
 */

#include "window.h"
#include <stdbool.h>

/**
 * \brief Pointeur représentant le gestionnaire d'entrées.
 */
typedef struct input_s* input;

/**
 * \brief Crée et initialise un gestionnaire d'entrées lié à une fenêtre.
 *
 * \param w La fenêtre sur laquelle écouter les événements d'entrée.
 * \return Un pointeur \a input alloué et initialisé.
 */
input create_input(window w);

/**
 * \brief Libère la mémoire allouée pour le gestionnaire d'entrées.
 *
 * \param in Le gestionnaire d'entrées à détruire.
 */
void free_input(input in);

/**
 * \brief Met à jour l'état actuel des entrées.
 *
 * Doit être appelée à chaque itération de la boucle principale pour 
 * rafraîchir l'état des touches ou de la souris.
 *
 * \param in Le gestionnaire d'entrées à mettre à jour.
 */
void update_input(input in);

/**
 * \brief Indique si l'action "Avancer" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_avance(input in);

/**
 * \brief Indique si l'action "Reculer" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_recul(input in);

/**
 * \brief Indique si l'action "Aller à gauche" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_gauche(input in);

/**
 * \brief Indique si l'action "Aller à droite" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_droite(input in);

/**
 * \brief Indique si l'action "Monter" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_monte(input in);

/**
 * \brief Indique si l'action "Descendre" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_descend(input in);

/**
 * \brief Indique si l'action "Tourner la caméra vers la gauche" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_tourne_gauche(input in);

/**
 * \brief Indique si l'action "Tourner la caméra vers la droite" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_tourne_droite(input in);

/**
 * \brief Indique si l'action "Tourner la caméra vers le haut" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_tourne_haut(input in);

/**
 * \brief Indique si l'action "Tourner la caméra vers le bas" est activée.
 *
 * \param in Le gestionnaire d'entrées.
 * \return true si la touche correspondante est maintenue, false sinon.
 */
bool input_tourne_bas(input in);

#endif // INPUT_H