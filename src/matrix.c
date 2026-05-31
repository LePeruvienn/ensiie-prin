/**
 * @file matrix.c
 * @brief Implémentation de la bibliothèque de calcul matriciel 4x4 et 3x3.
 */

#include "matrix.h"
#include "logger.h"

#include <stdio.h>
#include <stdlib.h>


struct mat4 {
    float data[4][4];
};

struct mat3 {
    float data[3][3];
};


mat4 create_mat4(float i1, float j1, float k1, float l1,
                 float i2, float j2, float k2, float l2,
                 float i3, float j3, float k3, float l3,
                 float i4, float j4, float k4, float l4) 
{
    mat4 m = (mat4)malloc(sizeof(struct mat4));
    if (m == NULL) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée pour mat4.\n");
        return NULL;
    }

    m->data[0][0] = i1; m->data[0][1] = j1; m->data[0][2] = k1; m->data[0][3] = l1;
    m->data[1][0] = i2; m->data[1][1] = j2; m->data[1][2] = k2; m->data[1][3] = l2;
    m->data[2][0] = i3; m->data[2][1] = j3; m->data[2][2] = k3; m->data[2][3] = l3;
    m->data[3][0] = i4; m->data[3][1] = j4; m->data[3][2] = k4; m->data[3][3] = l4;

    return m;
}

mat4 create_mat4_identity() {
    return create_mat4(1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f, 0.0f, 0.0f,
                       0.0f, 0.0f, 1.0f, 0.0f,
                       0.0f, 0.0f, 0.0f, 1.0f);
}

void free_mat4(mat4 m) {
    if (m == NULL) {
        fprintf(stderr, "Erreur : Tentative de libération d'une matrice mat4 NULL.\n");
        return;
    }
    free(m);
}

mat3 create_mat3(float i1, float j1, float k1,
                 float i2, float j2, float k2,
                 float i3, float j3, float k3) 
{
    mat3 m = (mat3)malloc(sizeof(struct mat3));
    if (m == NULL) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée pour mat3.\n");
        return NULL;
    }

    m->data[0][0] = i1; m->data[0][1] = j1; m->data[0][2] = k1;
    m->data[1][0] = i2; m->data[1][1] = j2; m->data[1][2] = k2;
    m->data[2][0] = i3; m->data[2][1] = j3; m->data[2][2] = k3;

    return m;
}

mat3 create_mat3_identity() {
    return create_mat3(1.0f, 0.0f, 0.0f,
                       0.0f, 1.0f, 0.0f,
                       0.0f, 0.0f, 1.0f);
}

void free_mat3(mat3 m) {
    if (m == NULL) {
        fprintf(stderr, "Erreur : Tentative de libération d'une matrice mat3 NULL.\n");
        return;
    }
    free(m);
}


float mat4_get(mat4 m, unsigned int row, unsigned int col) {
    if (m == NULL || row >= 4 || col >= 4) {
        fprintf(stderr, "Erreur : Accès mat4_get hors limites ou matrice NULL.\n");
        return 0.0f;
    }
    return m->data[row][col];
}

void mat4_set(mat4 m, unsigned int row, unsigned int col, float value) {
    if (m == NULL || row >= 4 || col >= 4) {
        fprintf(stderr, "Erreur : Affectation mat4_set hors limites ou matrice NULL.\n");
        return;
    }
    m->data[row][col] = value;
}

float mat3_get(mat3 m, unsigned int row, unsigned int col) {
    if (m == NULL || row >= 3 || col >= 3) {
        fprintf(stderr, "Erreur : Accès mat3_get hors limites ou matrice NULL.\n");
        return 0.0f;
    }
    return m->data[row][col];
}

void mat3_set(mat3 m, unsigned int row, unsigned int col, float value) {
    if (m == NULL || row >= 3 || col >= 3) {
        fprintf(stderr, "Erreur : Affectation mat3_set hors limites ou matrice NULL.\n");
        return;
    }
    m->data[row][col] = value;
}


void mat4_add(mat4 a, mat4 b, mat4 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }
}

void mat4_sub(mat4 a, mat4 b, mat4 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->data[i][j] = a->data[i][j] - b->data[i][j];
        }
    }
}

void mat4_mul(mat4 a, mat4 b, mat4 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->data[i][j] = 0.0f;
            for (int k = 0; k < 4; k++) {
                out->data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
}

void mat4_scale(mat4 a, float scalar, mat4 out) {
    if (!a || !out) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->data[i][j] = a->data[i][j] * scalar;
        }
    }
}

void mat4_transpose(mat4 a, mat4 out) {
    if (!a || !out) return;
    
    if (a == out) {
        for (int i = 0; i < 4; i++) {
            for (int j = i + 1; j < 4; j++) {
                float tmp = a->data[i][j];
                a->data[i][j] = a->data[j][i];
                a->data[j][i] = tmp;
            }
        }
    } else {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                out->data[j][i] = a->data[i][j];
            }
        }
    }
}

void mat3_add(mat3 a, mat3 b, mat3 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }
}

void mat3_sub(mat3 a, mat3 b, mat3 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->data[i][j] = a->data[i][j] - b->data[i][j];
        }
    }
}

void mat3_mul(mat3 a, mat3 b, mat3 out) {
    if (!a || !b || !out) return;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->data[i][j] = 0.0f;
            for (int k = 0; k < 3; k++) {
                out->data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
}

void mat3_scale(mat3 a, float scalar, mat3 out) {
    if (!a || !out) return;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->data[i][j] = a->data[i][j] * scalar;
        }
    }
}

void mat3_transpose(mat3 a, mat3 out) {
    if (!a || !out) return;
    
    if (a == out) {
        for (int i = 0; i < 3; i++) {
            for (int j = i + 1; j < 3; j++) {
                float tmp = a->data[i][j];
                a->data[i][j] = a->data[j][i];
                a->data[j][i] = tmp;
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                out->data[j][i] = a->data[i][j];
            }
        }
    }
}

void mat4_print(mat4 m)
{
	if (m == NULL)
	{
		LOG_ERROR("mat4 NULL au moment du print.");
		return;
	}

	for (int i = 0; i < 4; i++)
	{
		printf("( ");
		for (int j = 0; j < 4; j++)
		{
			printf("%9.4f ", m->data[i][j]);
		}
		printf(" )\n");
	}
}

float* mat4_get_data(mat4 m)
{
	return &m->data[0][0];
}
