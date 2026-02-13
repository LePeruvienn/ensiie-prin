#ifndef DISTRIBUTIONS_H
#define DISTRIBUTIONS_H


/**
 * @file distributions.h
 * @brief Ensemble de fonctions de générations de nombres aléatoires
 *
 * Ce fichier décrit un ensemble de fonctions de générations aléatoires de nombres.
 * Il contient 4 fonctions :
 *  - uniform(float a, float b) permet de générer un float aléatoire compris entre a et b
 *  - normal(float mu, float sigma) permet de générer un float aléatoire qui suit une loi Normal N de paramètres (mu,sigma)
 *  - exponential(float k) permet de générer un float aléatoire qui suit une loi exponentielle de paramètre K 
 *  - discrete(int  n >=1, float t[n], float p[n]) permet de générer un float aléatoire dans t[i] tout avec une probabilité p[i]
 
 */
 
 /**
 * @brief Génère un float aléatoire @a c compris entre les paramètres \a a et \a b.
 *
 * Génère un float @a c, générés uniforméméent entre a et b.
 *
 * @attention a et b doivent être des floats.
 *
 * @param a Borne inférieure.
 * @param b Borne supérieure.

 * @return Un float aléatoire dans l’intervalle [a, b]. 
 */


float uniform(float a, float b);


 /**
 * @brief Génère un float aléatoire @a c tout en suivant un loi Normal N de paramètres \a mu et \a sigma.
 *
 * Génère un float @a c, suivant une loi Normal N.
 *
 * @attention mu et sigma doivent être des floats.
 *
 * @param mu Moyenne de la loi normale.
 * @param sigma Écart-type de la loi normale.

 * @return Un float aléatoire suivant N(mu, sigma). 
 
 */

float normal(float mu, float sigma);



 /**
 * @brief Génère un float aléatoire @a c tout en suivant un loi exponentielle de paramètre \a k.
 *
 * Génère un float @a c, suivant une loi exponentielle k.
 *
 * @attention k doit être un float.
 *
 * @param k  Un float.
 * @return Float aléatoire @a c suivant une loi exponentielle de paramètre k.
 * @pre k > 0
 */

float exponential(float k);



 /**
 * @brief Génère un float aléatoire @a c tout en suivant une loi de probabilité discrète.
 *
 * Retourne une valeur t[i] avec une probabilité p[i].

 * @attention La somme des éléments de p doit être égale à 1. Tout élément du tableau de p se doit d'être positif
 *
 * @param n Taille des tableaux (n >= 1).
 * @param t Tableau des valeurs possibles de taille n.
 * @param p Tableau des probabilités associées de taille n.
 * @return Une valeur t[i] choisie selon la distribution p.

 * @pre n >= 1
 * @pre La somme des p[i] vaut 1
 * @pre Tous les p[i] sont positifs
 */
 
 float discrete(int n, float t[], float p[]);



#endif // DISTRIBUTIONS_H
