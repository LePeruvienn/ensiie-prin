#ifndef INPUT_H
#define INPUT_H

#include "window.h"
#include <stdbool.h>

typedef struct input_s* input;

input create_input(window w);
void free_input(input in);
void update_input(input in);

// Abstraction des actions clavier
bool input_avance(input in);
bool input_recul(input in);
bool input_gauche(input in);
bool input_droite(input in);
bool input_monte(input in);
bool input_descend(input in);

// Abstraction pour les rotations caméra (touches directionnelles)
bool input_tourne_gauche(input in);
bool input_tourne_droite(input in);
bool input_tourne_haut(input in);
bool input_tourne_bas(input in);

#endif