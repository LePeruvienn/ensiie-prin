/**
 * @file matrix.h
 * @brief Bibliothèque de calcul matriciel — matrices 4x4 (et 3x3 optionnel).
 *
 * Ce module fournit un type @c matrix4 représentant une matrice de taille 4×4
 * ainsi que l'ensemble des opérations arithmétiques classiques :
 * addition, soustraction, multiplication (matrice × matrice et matrice × scalaire)
 * et transposition.
 *
 * Un second type @c matrix3 est également disponible pour les matrices 3×3,
 * avec les mêmes opérations.
 *
 */

#ifndef MATRIX_H
#define MATRIX_H


/**
 * @brief Matrice 4×4 de flottants.
 *
 * Les éléments sont stockés en ordre row-major :
 * @c m[ligne][colonne].
 */
typedef struct {
    float m[4][4]; /**< Tableau 2D des coefficients (ligne × colonne). */
} matrix4;

/**
 * @brief Matrice 3×3 de flottants (optionnel).
 *
 * Les éléments sont stockés  :
 * @c m[ligne][colonne].
 */
typedef struct {
    float m[3][3]; /**< Tableau 2D des coefficients (ligne × colonne). */
} Matrix3;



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
void mat4_add(const matrix4 *a, const matrix4 *b, matrix4 *out);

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
void mat4_sub(const matrix4 *a, const matrix4 *b, matrix4 *out);

/**
 * @brief Multiplie deux matrices 4×4 (produit matriciel standard).
 *
 * Effectue le produit matriciel @c a × @c b et place le résultat dans @c out.
 *
 * @warning @c out ne doit pas être le même pointeur que @c a ou @c b,
 *          sous peine de résultats incorrects.
 *
 * @param[in]  a   Matrice de gauche.
 * @param[in]  b   Matrice de droite.
 * @param[out] out Matrice résultat.
 */
void mat4_mul(const matrix4 *a, const matrix4 *b, matrix4 *out);

/**
 * @brief Multiplie une matrice 4×4 par un coefficient.
 *
 * Multiplie chaque coefficient de @c a par @c scalar et place le résultat
 * dans @c out.
 *
 * @param[in]  a      Matrice opérande.
 * @param[in]  scalar Valeur scalaire multiplicatrice.
 * @param[out] out    Matrice résultat.
 */
void mat4_scale(const matrix4 *a, float scalar, matrix4 *out);

/**
 * @brief Transpose une matrice 4×4.
 *
 * Calcule la transposée de @c a (échange lignes et colonnes) et place
 * le résultat dans @c out.
 *
 * @param[in]  a   Matrice à transposer.
 * @param[out] out Matrice transposée.
 */
void mat4_transpose(const matrix4 *a, matrix4 *out);


/** 
 * @brief Additionne deux matrices 3×3.
 *
 * @param[in]  a   Première matrice opérande.
 * @param[in]  b   Seconde matrice opérande.
 * @param[out] out Matrice résultat.
 */
void mat3_add(const matrix3 *a, const matrix3 *b, matrix3 *out);

/**
 * @brief Soustrait deux matrices 3×3.
 *
 * @param[in]  a   Matrice dont on soustrait.
 * @param[in]  b   Matrice à soustraire.
 * @param[out] out Matrice résultat.
 */
void mat3_sub(const matrix3 *a, const matrix3 *b, matrix3 *out);

/**
 * @brief Multiplie deux matrices 3×3.
 *
 * @warning @c out ne doit pas être le même pointeur que @c a ou @c b.
 *
 * @param[in]  a   Matrice de gauche.
 * @param[in]  b   Matrice de droite.
 * @param[out] out Matrice résultat.
 */
void mat3_mul(const matrix3 *a, const matrix3 *b, matrix3 *out);

/**
 * @brief Multiplie une matrice 3×3 par un scalaire.
 *
 * @param[in]  a      Matrice opérande.
 * @param[in]  scalar Valeur scalaire multiplicatrice.
 * @param[out] out    Matrice résultat.
 */
void mat3_scale(const matrix3 *a, float scalar, matrix3 *out);

/**
 * @brief Transpose une matrice 3×3.
 *
 * @param[in]  a   Matrice à transposer.
 * @param[out] out Matrice transposée. 
 */
void mat3_transpose(const matrix3 *a, matrix3 *out);

#endif /* MATRIX_H */