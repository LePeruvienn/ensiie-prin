#ifndef GUI_H
#define GUI_H

#include "environment.h"
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>

/**
 * \file gui.h
 * \brief Interface Nuklear pour controller la simulation en temps réele.
 * 
 * La structure gui_config_t c'est ce qui permet de comuniquer
 * les actions de l'utilisateur vers la tache H.4 (Maxence).
 * 
 * Pour résumee : le GUI modifie les champs de g_gui_config,
 * et H.4 les lis dans la boucle principale pour faire les actions.
 */

// Structure de config partagé entre le GUI et la physique
typedef struct {
    int np;                // nb particules
    int ns;                // nb sources
    float rp;              // rayon interaction particules
    float is;              // intensité sources
    float time_factor;     // facteur vitesse temps (1.0 = normal)

    // flags pour les actions — Maxence doit les lire et remettre a 0
    int should_reset;      // 1 = relancer la simu
    int should_add_part;   // 1 = ajouter une particule
    int should_remove_part;// 1 = enlever une particule
} gui_config_t;

extern gui_config_t g_gui_config;

/**
 * \brief Initialise le contexte Nuklear avec GLFW et OpenGL 3.
 * \param window pointeur vers la fenetre GLFW
 */
void init_gui(GLFWwindow* window);

/**
 * \brief Dessine l'interface de controle de la simulation.
 * \param e l'environement actif
 */
void render_gui(env e);

/**
 * \brief Libère les ressources Nuklear proprement.
 */
void shutdown_gui(void);

// callbacks nuklear a brancher sur GLFW (dans init_window)
void nk_glfw3_char_callback(GLFWwindow *win, unsigned int codepoint);
void nk_glfw3_key_callback(GLFWwindow *win, int key, int scancode, int action, int mods);
void nk_gflw3_scroll_callback(GLFWwindow *win, double xoff, double yoff);
void nk_glfw3_mouse_button_callback(GLFWwindow *win, int button, int action, int mods);

#endif // GUI_H

