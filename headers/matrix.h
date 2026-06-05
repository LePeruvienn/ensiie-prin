/**
 * @file matrix.h
 * @brief Implémentation de la bibliothèque de calcul matriciel 4x4 et 3x3.
 *
 * Ce module fournit deux types  @c mat4 et @c mat3 représentant
 * respectivement des matrices 4×4 et 3×3, ainsi que l'ensemble des opérations
 * arithmétiques classiques : addition, soustraction, multiplication
 * (matrice × matrice et matrice × scalaire) et transposition.
 *
 * @c create_mat4 /
 * @c create_mat3 @c free_mat4 / @c free_mat3.
 *
 */

#ifndef MATRIX_H
#define MATRIX_H

/* =========================================================================
 * Types opaques
 * ========================================================================= */

/**
 * @brief Type opaque représentant une matrice 4×4 de flottants.
 *
 * Les éléments sont stockés en ordre row-major.
 * Ne pas manipuler le pointeur directement — utiliser les fonctions du module.
 */
typedef struct mat4* mat4;

/**
 * @brief Type opaque représentant une matrice 3×3 de flottants (optionnel).
 *
 * Les éléments sont stockés en ordre row-major.
 * Ne pas manipuler le pointeur directement — utiliser les fonctions du module.
 */
typedef struct mat3* mat3;


/**
 * @brief Crée une nouvelle matrice 4×4.
 *
 * @return Pointeur vers la matrice allouée, ou @c NULL en cas d'échec.
 */
mat4 create_mat4(float i1, float j1, float k1, float l1,
                 float i2, float j2, float k2, float l2,
                 float i3, float j3, float k3, float l3,
                 float i4, float j4, float k4, float l4);

/**
 * @brief Crée une nouvelle matrice 4×4 identité
 *
 * @return Pointeur vers la matrice allouée, ou @c NULL en cas d'échec.
 */
mat4 create_mat4_identity();

/**
 * @brief Libère la mémoire d'une matrice 4×4.
 *
 * @param[in] m Matrice à libérer. Si @c NULL, un message d'erreur est loggué.
 */
void free_mat4(mat4 m);



/**
 * @brief Crée une nouvelle matrice 3×3.
 *
 * @return Pointeur vers la matrice allouée, ou @c NULL en cas d'échec.
 */
mat3 create_mat3(float i1, float j1, float k1,
                 float i2, float j2, float k2,
                 float i3, float j3, float k3);


                 /**
 * @brief Crée une nouvelle matrice 3×3 identité
 *
 * @return Pointeur vers la matrice allouée, ou @c NULL en cas d'échec.
 */
mat3 create_mat3_identity();

/*
 * @brief Libère la mémoire d'une matrice 3×3.
 *
 * @param[in] m Matrice à libérer. Si @c NULL, un message d'erreur est loggué.
 */
void free_mat3(mat3 m);



/**
 * @brief Retourne le coefficient à la position (row, col) d'une matrice 4×4.
 *
 * @param[in] m   Matrice source.
 * @param[in] row Indice de ligne   (0 à 3).
 * @param[in] col Indice de colonne (0 à 3).
 * @return Valeur du coefficient, ou @c 0.0 en cas d'erreur.
 */
float mat4_get(mat4 m, unsigned int row, unsigned int col);

/**
 * @brief Affecte le coefficient à la position (row, col) d'une matrice 4×4.
 *
 * @param[in] m     Matrice cible.
 * @param[in] row   Indice de ligne   (0 à 3).
 * @param[in] col   Indice de colonne (0 à 3).
 * @param[in] value Valeur à affecter.
 */
void mat4_set(mat4 m, unsigned int row, unsigned int col, float value);


/**
 * @brief Retourne le coefficient à la position (row, col) d'une matrice 3×3.
 *
 * @param[in] m   Matrice source.
 * @param[in] row Indice de ligne   (0 à 2).
 * @param[in] col Indice de colonne (0 à 2).
 * @return Valeur du coefficient, ou @c 0.0 en cas d'erreur.
 */
float mat3_get(mat3 m, unsigned int row, unsigned int col);

/**
 * @brief Affecte le coefficient à la position (row, col) d'une matrice 3×3.
 *
 * @param[in] m     Matrice cible.
 * @param[in] row   Indice de ligne   (0 à 2).
 * @param[in] col   Indice de colonne (0 à 2).
 * @param[in] value Valeur à affecter.
 */
void mat3_set(mat3 m, unsigned int row, unsigned int col, float value);



/**
 * @brief Additionne deux matrices 4×4.
 *
 * Calcule @c a + @c b coefficient par coefficient et place le résultat
 * dans @c out.
 *
 * @param[in]  a   Première matrice opérande.
 * @param[in]  b   Seconde matrice opérande.
 * @param[out] out Matrice résultat.
 */
void mat4_add(mat4 a, mat4 b, mat4 out);

/**
 * @brief Soustrait deux matrices 4×4.
 *
 * Calcule @c a - @c b coefficient par coefficient et place le résultat
 * dans @c out.
 *
 * @param[in]  a   Matrice dont on soustrait.
 * @param[in]  b   Matrice à soustraire.
 * @param[out] out Matrice résultat.
 */
void mat4_sub(mat4 a, mat4 b, mat4 out);

/**
 * @brief Multiplie deux matrices 4×4 (produit matriciel standard).
 *
 * Effectue le produit matriciel @c a × @c b et place le résultat dans @c out.
 *
 * @warning @c out ne doit pas être le même pointeur que @c a ou @c b.
 *
 * @param[in]  a   Matrice de gauche.
 * @param[in]  b   Matrice de droite.
 * @param[out] out Matrice résultat.
 */
void mat4_mul(mat4 a, mat4 b, mat4 out);

/**
 * @brief Multiplie une matrice 4×4 par un scalaire.
 *
 * @param[in]  a      Matrice opérande.
 * @param[in]  scalar Valeur scalaire multiplicatrice.
 * @param[out] out    Matrice résultat.
 */
void mat4_scale(mat4 a, float scalar, mat4 out);

/**
 * @brief Transpose une matrice 4×4.
 *
 * @param[in]  a   Matrice à transposer.
 * @param[out] out Matrice transposée.
 *                
 */
void mat4_transpose(mat4 a, mat4 out);


/**
 * @brief Additionne deux matrices 3×3.
 *
 * @param[in]  a   Première matrice opérande.
 * @param[in]  b   Seconde matrice opérande.
 * @param[out] out Matrice résultat.
 */
void mat3_add(mat3 a, mat3 b, mat3 out);

/**
 * @brief Soustrait deux matrices 3×3.
 *
 * @param[in]  a   Matrice dont on soustrait.
 * @param[in]  b   Matrice à soustraire.
 * @param[out] out Matrice résultat.
 */
void mat3_sub(mat3 a, mat3 b, mat3 out);

/**
 * @brief Multiplie deux matrices 3×3.
 *
 * @warning @c out ne doit pas être le même pointeur que @c a ou @c b.
 *
 * @param[in]  a   Matrice de gauche.
 * @param[in]  b   Matrice de droite.
 * @param[out] out Matrice résultat.
 */
void mat3_mul(mat3 a, mat3 b, mat3 out);

/**
 * @brief Multiplie une matrice 3×3 par un scalaire.
 *
 * @param[in]  a      Matrice opérande.
 * @param[in]  scalar Valeur scalaire multiplicatrice.
 * @param[out] out    Matrice résultat.
 */
void mat3_scale(mat3 a, float scalar, mat3 out);

/**
 * @brief Transpose une matrice 3×3.
 *
 * @param[in]  a   Matrice à transposer.
 * @param[out] out Matrice transposée. 
 */
void mat3_transpose(mat3 a, mat3 out);



/**
 * @brief Récupère le buffer d'une matrice de taille 4×4.
 *
 * @param[in]  m   Matrice dont on veut récupérer les données.
 * @return buffer de la matrice
 */
float* mat4_get_data(mat4 m);

/**
 * @brief Affiche une matrice de taille 4×4.
 *
 * @param[in]  m   Matrice à afficher.
 */
void mat4_print(mat4 m);

#endif /* MATRIX_H */
