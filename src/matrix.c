/**
 * @file matrix.c
 * @brief Implémentation de la bibliothèque de calcul matriciel.
 *
 * Voir matrix.h pour la documentation complète de chaque fonction.
 */

#include "matrix.h"


void mat4_add(const matrix4 *a, const matrix4 *b, matrix4 *out)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            out->m[i][j] = a->m[i][j] + b->m[i][j];
}

void mat4_sub(const matrix4 *a, const matrix4 *b, matrix4 *out)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            out->m[i][j] = a->m[i][j] - b->m[i][j];
}

void mat4_mul(const matrix4 *a, const matrix4 *b, matrix4 *out)
{
    matrix4 tmp = {{{0}}};

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                tmp.m[i][j] += a->m[i][k] * b->m[k][j];

    *out = tmp;
}

void mat4_scale(const matrix4 *a, float scalar, matrix4 *out)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            out->m[i][j] = a->m[i][j] * scalar;
}

void mat4_transpose(const matrix4 *a, matrix4 *out)
{
    matrix4 tmp;

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tmp.m[j][i] = a->m[i][j];

    *out = tmp;
}


void mat3_add(const matrix3 *a, const matrix3 *b, matrix3 *out)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            out->m[i][j] = a->m[i][j] + b->m[i][j];
}

void mat3_sub(const matrix3 *a, const matrix3 *b, matrix3 *out)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            out->m[i][j] = a->m[i][j] - b->m[i][j];
}

void mat3_mul(const matrix3 *a, const matrix3 *b, matrix3 *out)
{
    matrix3 tmp = {{{0}}};

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                tmp.m[i][j] += a->m[i][k] * b->m[k][j];

    *out = tmp;
}

void mat3_scale(const matrix3 *a, float scalar, matrix3 *out)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            out->m[i][j] = a->m[i][j] * scalar;
}

void mat3_transpose(const matrix3 *a, matrix3 *out)
{
    matrix3 tmp;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            tmp.m[j][i] = a->m[i][j];

    *out = tmp;
}