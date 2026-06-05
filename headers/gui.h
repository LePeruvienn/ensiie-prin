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
 * Pour résumée : le GUI modifie les champs de g_gui_config,
 * et H.4 les lis dans la boucle principale pour faire les actions.
 */

// les skybox disponble dans le dossier assets
#define SKYBOX_SKYVOID      0
#define SKYBOX_YOKOHAMA     1
#define SKYBOX_SANFRANSISCO 2
#define SKYBOX_POWERLINES   3

// lois de distribution pour la génération
#define DIST_UNIFORM 0
#define DIST_NORMAL  1

// Structure de config partagé entre le GUI et la physique (tout est la dedans)
typedef struct {
    // --- Simulation ---
    int np;                // nb particules
    int ns;                // nb sources
    float rp;              // rayon interaction particules
    float is;              // intensité sources
    float time_factor;     // facteur vitesse du temps (1.0 = normal, 0 = pause)

    // dimention de l'env (affichage seulement pour l'instant)
    float env_w;           // largeur
    float env_h;           // hauteur
    float env_l;           // longueur

    // masse particules
    float mass_max;        // masse max
    float mass_min;        // masse min
    int distribution_type; // type de loi de distribution (DIST_UNIFORM ou DIST_NORMAL)

    // --- Graphisme ---
    float particle_size;   // taille affichage des particules
    float source_size;     // taille affichage des sources
    int skybox_id;         // index de la skybox active
    float ambient_light;   // intensité lumiere ambiante (0 a 100%)
    float light_pos[3];    // position de la lumiere (X, Y, Z)
    float light_color[3];  // couleur de la lumiere (R, G, B) de 0 a 1
    int max_fps;           // fps maximum de la simulation (input/reglage)
    float render_time;     // temps de rendu (ms) pour l'affichage performance
    float physics_time;    // temps de calcul physique (ms)

    // --- Flags d'actions --- Maxence doit les lires et remettre a 0
    int should_reset;      // 1 = relancer la simu
    int should_add_part;   // 1 = ajouter une particule
    int should_remove_part;// 1 = enlever une particule
    int should_add_src;    // 1 = ajouter une source
    int should_remove_src; // 1 = enlever une source
    int is_paused;         // 1 = simulation en pause
    int is_running;        // 1 = simulation active (bouton Start appuyé)
} gui_config_t;

extern gui_config_t g_gui_config;

/**
 * \brief Récupere un pointeur ver la config active du GUI pour l'utiliser plus facilment.
 * \return Pointeur vers la structure globale g_gui_config
 */
gui_config_t* get_gui_config(void);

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

// callbacks nuklear a branché sur GLFW (dans init_window)
void nk_glfw3_char_callback(GLFWwindow *win, unsigned int codepoint);
void nk_glfw3_key_callback(GLFWwindow *win, int key, int scancode, int action, int mods);
void nk_gflw3_scroll_callback(GLFWwindow *win, double xoff, double yoff);
void nk_glfw3_mouse_button_callback(GLFWwindow *win, int button, int action, int mods);

#endif // GUI_H

