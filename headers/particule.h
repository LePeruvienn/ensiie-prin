#ifndef PARTICULE_H
#define PARTICULE_H

#include "vector.h"

/**
* \file particule.h
* 
* \brief Ce fichier décrit le type \a particule ainsi que toutes les fonctions qui lui sont propres
*
* Il contient 11 fonction et un type particule :
* 
*  - le type particule représente les particules
*  - create_particule(float x, float y, float vx, float vy);
*  - free_particule(particule p);
*  - get_x(particule p);
*  - get_y(particule p);
*  - get_vx(particule p);
*  - get_vy(particule p);
*  - get_masse(particule p);
*  - set_position(particule p, float x, float y);
*  - set_speed(particule p, float x, float y);
*  - move(particule p, float dt);
*  - distanceve(particule p1, particule p2);
*/

/**
* \brief Type représentant une particule
*/
typedef struct particule_s* particule;

/** 
* \brief Fonction qui prend en entrée quatre floats \a x, \a y, \a vx, \a vy,
* qui alloue la mémoire pour une particule positionnée en ( \a x, \a y)
* et dont la vitesse est le vecteur ( \a vx, \a vy).
* \attention Si la vitesse n'est pas unitaire, le vecteur est normalisé
* \param x position x de la particule
* \param y position y de la particule
* \param z position z de la particule
* \param vx vélocité x de la particule
* \param vy vélocité y de la particule
* \param vz vélocité z de la particule
* \param masse masse de la particule
*/
particule create_particule(float x, float y, float z,
                           float vx, float vy, float vz, float masse);

/** 
* \brief Fonction qui prend en entrée une particule \a p, libère la mémoire allouée 
* pour la créer et ne renvoie rien.
* \param p Particule à libérer
*/
void free_particule(particule p);

/** 
* \brief Fonction qui retourne le vecteur position de la particule
* \param p Particule dont on veut l'abscisse
* \return vecteur position
*/
vec get_pos(particule p);

/** 
* \brief Fonction qui retourne le vecteur vélocité de la particule
* \param p Particule dont on veut l'abscisse
* \return vecteur vélocité
*/
vec get_vel(particule p);

/** 
* \brief Fonction qui retourne l'abscisse de la particule \a p
* \param p Particule dont on veut l'abscisse
* \return Abscisse de la particule
*/
float get_x(particule p);

/** 
* \brief Fonction qui retourne l'ordonnée de la particule \a p
* \param p Particule dont on veut l'ordonnée
* \return Ordonnée de la particule
*/
float get_y(particule p);

/** 
* \brief Fonction qui retourne la position z de la particule \a p
* \param p Particule dont on veut l'ordonnée
* \return position z de la particule
*/
float get_z(particule p);

/** 
* \brief Fonction qui retourne la vitesse horizontale de la particule \a p
* \param p Particule dont on veut la vitesse horizontale
* \return Vitesse horizontale de la particule
*/
float get_vx(particule p);

/** 
* \brief Fonction qui retourne la vitesse verticale de la particule \a p
* \param p Particule dont on veut la vitesse verticale
* \return Vitesse verticale de la particule
*/
float get_vy(particule p);

/** 
* \brief Fonction qui retourne la vélocité z de la particule \a p
* \param p Particule dont on veut la vitesse verticale
* \return Vitesse verticale de la particule
*/
float get_vz(particule p);

/** 
* \brief Fonction qui retourne la masse de la particule \a p
* \param p Particule dont on veut la vitesse verticale
* \return masse de la particule
*/
float get_masse(particule p);

/** 
* \brief Fonction qui place la particule \a p en position ( \a x, \a y )
* \param p Particule qu'on veut placer
*/
void set_position(particule p, float x, float y, float z);

/** 
* \brief Fonction qui remplace la vitesse de la particule \a p par ( \a vx, \a vy )
* \param p Particule dont on veut modifier la vitesse
* \attention Si la vitesse n'est pas unitaire, le vecteur est normalisé
*/
void set_speed(particule p, float x, float y, float z);

/** 
* \brief Fonction qui prend en entrée une particule \a p
* et un float \a dt et qui modifie la position de la particule 
* comme si elle se déplaçait en ligne droite pendant \a dt secondes.
* \param p Particule qu'on veut déplacer
* \param dt Temps du déplacement en secondes
*/
void move(particule p, float dt);

/** 
* \brief Fonction qui prend en entrée deux particules et 
* renvoie la distance euclidienne entre leurs positions.
* \param p1 Particule 1
* \param p2 Particule 2
* \return Distance euclidienne entre les positions des particules
*/
float distanceve(particule p1, particule p2);

#endif // PARTICULES_H
