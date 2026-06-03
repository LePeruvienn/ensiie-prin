/*
 * Interface Nuklear pour controler la simulation.
 * C'est du GUI immédiat donc on redessine tout a chaque frame.
 * 
 * Les commentaire "H.4 (Maxence)" c'est pour indiquer
 * ce qu'il faut brancher coté physique / temps réelle pour faire l'action.
 */

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT

#include <math.h>
#define NK_INV_SQRT(x) (1.0f/sqrtf(x))

#define NK_IMPLEMENTATION
#define NK_GLFW_GL3_IMPLEMENTATION
#include "glad/glad.h"
#include "nuklear.h"
#include "nuklear_glfw_gl3.h"
#include "gui.h"
#include "environment.h"

#include <GLFW/glfw3.h>
#include <stdio.h>

// variable globale — on la partage avec main.c via extern
gui_config_t g_gui_config = {
    .np = 0,
    .ns = 0,
    .rp = 0.0f,
    .is = 0.0f,
    .time_factor = 1.0f,
    .env_w = 100.0f,
    .env_h = 100.0f,
    .env_l = 100.0f,
    .mass_max = 20.0f,
    .mass_min = 1.0f,
    .distribution_type = DIST_UNIFORM,
    .particle_size = 50.0f,
    .source_size = 50.0f,
    .skybox_id = SKYBOX_SKYVOID,
    .ambient_light = 20.0f,
    .light_pos = {100.0f, 100.0f, 100.0f},
    .light_color = {1.0f, 1.0f, 0.5f},
    .max_fps = 60,
    .render_time = 0.0f,
    .physics_time = 0.0f,
    .should_reset = 0,
    .should_add_part = 0,
    .should_remove_part = 0,
    .should_add_src = 0,
    .should_remove_src = 0,
    .is_paused = 0,
    .is_running = 1
};

// renvoit l'adresse de g_gui_config pour evité de passer par des callback
gui_config_t* get_gui_config(void)
{
    return &g_gui_config;
}

static struct nk_glfw s_nk_glfw;
static struct nk_context *s_nk_ctx = NULL;

/*
 * Theme sombre
 */
static void set_theme(struct nk_context *ctx)
{
    struct nk_color table[NK_COLOR_COUNT];

    // couleur de base
    table[NK_COLOR_TEXT]                    = nk_rgba(220, 220, 220, 255);
    table[NK_COLOR_WINDOW]                  = nk_rgba(32, 34, 40, 235);
    table[NK_COLOR_HEADER]                  = nk_rgba(46, 50, 60, 255);
    table[NK_COLOR_BORDER]                  = nk_rgba(60, 64, 75, 255);

    // boutons
    table[NK_COLOR_BUTTON]                  = nk_rgba(50, 62, 85, 255);
    table[NK_COLOR_BUTTON_HOVER]            = nk_rgba(72, 88, 115, 255);
    table[NK_COLOR_BUTTON_ACTIVE]           = nk_rgba(95, 115, 150, 255);

    // toggles
    table[NK_COLOR_TOGGLE]                  = nk_rgba(100, 100, 120, 255);
    table[NK_COLOR_TOGGLE_HOVER]            = nk_rgba(120, 120, 140, 255);
    table[NK_COLOR_TOGGLE_CURSOR]           = nk_rgba(50, 62, 85, 255);
    table[NK_COLOR_SELECT]                  = nk_rgba(46, 50, 60, 255);
    table[NK_COLOR_SELECT_ACTIVE]           = nk_rgba(50, 62, 85, 255);

    // sliders
    table[NK_COLOR_SLIDER]                  = nk_rgba(42, 45, 52, 255);
    table[NK_COLOR_SLIDER_CURSOR]           = nk_rgba(85, 110, 145, 255);
    table[NK_COLOR_SLIDER_CURSOR_HOVER]     = nk_rgba(105, 135, 175, 255);
    table[NK_COLOR_SLIDER_CURSOR_ACTIVE]    = nk_rgba(125, 155, 205, 255);

    // le reste
    table[NK_COLOR_PROPERTY]                = nk_rgba(42, 45, 52, 255);
    table[NK_COLOR_EDIT]                    = nk_rgba(42, 45, 52, 255);
    table[NK_COLOR_EDIT_CURSOR]             = nk_rgba(220, 220, 220, 255);
    table[NK_COLOR_COMBO]                   = nk_rgba(42, 45, 52, 255);
    table[NK_COLOR_CHART]                   = nk_rgba(42, 45, 52, 255);
    table[NK_COLOR_CHART_COLOR]             = nk_rgba(85, 110, 145, 255);
    table[NK_COLOR_CHART_COLOR_HIGHLIGHT]   = nk_rgba(255, 60, 60, 255);
    table[NK_COLOR_SCROLLBAR]               = nk_rgba(32, 34, 40, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR]        = nk_rgba(52, 54, 60, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR_HOVER]  = nk_rgba(72, 74, 80, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(92, 94, 100, 255);
    table[NK_COLOR_TAB_HEADER]              = nk_rgba(46, 50, 60, 255);

    nk_style_from_table(ctx, table);
}

void init_gui(GLFWwindow* window)
{
    s_nk_ctx = nk_glfw3_init(&s_nk_glfw, window, NK_GLFW3_INSTALL_CALLBACKS);

    // on charge la font par defaut sa suffit
    struct nk_font_atlas *atlas;
    nk_glfw3_font_stash_begin(&s_nk_glfw, &atlas);
    nk_glfw3_font_stash_end(&s_nk_glfw);

    set_theme(s_nk_ctx);
}

// Séparateur visuel entre les section
static void gui_separator(void)
{
    nk_layout_row_dynamic(s_nk_ctx, 8, 1);
    nk_label(s_nk_ctx, "", NK_TEXT_LEFT);
    nk_layout_row_dynamic(s_nk_ctx, 2, 1);
    // on dessine un rectangle gris pour faire une ligne de séparation
    struct nk_rect bounds = nk_widget_bounds(s_nk_ctx);
    nk_spacing(s_nk_ctx, 1);
    struct nk_command_buffer *canvas = nk_window_get_canvas(s_nk_ctx);
    nk_fill_rect(canvas, bounds, 0, nk_rgba(80, 85, 100, 120));
    nk_layout_row_dynamic(s_nk_ctx, 8, 1);
    nk_label(s_nk_ctx, "", NK_TEXT_LEFT);
}

void render_gui(env e)
{
    if (!s_nk_ctx || !e) return;

    // premier frame : on recupère les valeur de l'env
    if (g_gui_config.np == 0) {
        g_gui_config.np = get_np(e);
        g_gui_config.ns = get_ns(e);
        g_gui_config.rp = get_rp(e);
        g_gui_config.is = get_is(e);
        g_gui_config.env_w = get_w(e);
        g_gui_config.env_h = get_h(e);
        g_gui_config.env_l = get_l(e);
    }

    nk_glfw3_new_frame(&s_nk_glfw);

    // on récupere la taille de la fenetre pour adapté le panel
    int win_w, win_h;
    glfwGetWindowSize(s_nk_glfw.win, &win_w, &win_h);

    int panel_w = (int)(win_w * 0.28f);
    if (panel_w < 300) panel_w = 300;
    if (panel_w > 420) panel_w = 420;

    // le panel prend presque toute la hauteur vu qu'il y a beaucoup de controles maintenant
    int panel_h = win_h - 40;
    if (panel_h < 600) panel_h = 600;

    if (nk_begin(s_nk_ctx, "Controle Simulation", nk_rect(20, 20, panel_w, panel_h),
                 NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE |
                 NK_WINDOW_MINIMIZABLE | NK_WINDOW_TITLE))
    {
        /* ========================================
         *  BOUTONS START / PAUSE / RESTART
         * ======================================== */

        nk_layout_row_dynamic(s_nk_ctx, 35, 3);
        if (nk_button_label(s_nk_ctx, "Start")) {
            g_gui_config.is_running = 1;
            g_gui_config.is_paused = 0;
        }
        if (nk_button_label(s_nk_ctx, "Pause")) {
            g_gui_config.is_paused = !g_gui_config.is_paused;

        }
        if (nk_button_label(s_nk_ctx, "Restart")) {
            g_gui_config.should_reset = 1;
            set_particles_positions(e);
            set_sources_positions(e);
        }

        /* Vitesse de la simu */
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char time_lbl[64];
        snprintf(time_lbl, sizeof(time_lbl), "Vitesse de la simulation : %.1f%%",
                 g_gui_config.time_factor * 100.0f);
        nk_label(s_nk_ctx, time_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float tf = g_gui_config.time_factor;
        nk_slider_float(s_nk_ctx, 0.0f, &tf, 10.0f, 0.01f);
        if (tf != g_gui_config.time_factor) {
            g_gui_config.time_factor = tf;
        }

        /* Dimensions de l'environnement */
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        float old_h = g_gui_config.env_h;
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Hauteur de l'environnement", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        nk_property_float(s_nk_ctx, "#", 1.0f, &g_gui_config.env_h, 1000.0f, 1.0f, 1.0f);
        nk_layout_row_end(s_nk_ctx);

        if (g_gui_config.env_h != old_h) {
            update_h(e);
        }

        float old_l = g_gui_config.env_l;
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Longueur de l'environment", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        nk_property_float(s_nk_ctx, "##", 1.0f, &g_gui_config.env_l, 1000.0f, 1.0f, 1.0f);
        nk_layout_row_end(s_nk_ctx);
        if (g_gui_config.env_l != old_l) {
            update_l(e);
        }

        float old_w = g_gui_config.env_w;
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Largeur de l'environment", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        nk_property_float(s_nk_ctx, "###", 1.0f, &g_gui_config.env_w, 1000.0f, 1.0f, 1.0f);
        nk_layout_row_end(s_nk_ctx);
        if (g_gui_config.env_w != old_w) {
            update_w(e);
        }

        gui_separator();

        /* ========================================
         *  SECTION PARTICULES
         * ======================================== */

        nk_layout_row_dynamic(s_nk_ctx, 28, 1);
        nk_label(s_nk_ctx, "Particules", NK_TEXT_CENTERED);

        // nombre de particule actuelles (editable directement)
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 28, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Nombre de particule actuelle", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        g_gui_config.np = get_np(e);
        int old_np = g_gui_config.np;
        nk_property_int(s_nk_ctx, "#NP", 0, &g_gui_config.np, 10000, 1, 5);
        nk_layout_row_end(s_nk_ctx);

        if (g_gui_config.np != old_np) {
            while (get_np(e) < g_gui_config.np) {
                add_particule(e);
            }
            while (get_np(e) > g_gui_config.np && get_np(e) > 0) {
                delete_random_particule(e);
            }
            g_gui_config.np = get_np(e);
        }

        // bouton + et - particules
        nk_layout_row_dynamic(s_nk_ctx, 35, 2);
        if (nk_button_label(s_nk_ctx, "Ajouter une particule")) {
            g_gui_config.should_add_part = 1;
            add_particule(e);
            g_gui_config.should_add_part = 0;
            g_gui_config.np = get_np(e);
        }
        if (nk_button_label(s_nk_ctx, "Supprimer une particule")) {
            if (get_np(e) > 0) {
                g_gui_config.should_remove_part = 1;
                delete_random_particule(e);
                g_gui_config.should_remove_part = 0;
                g_gui_config.np = get_np(e);
            }
        }

        // masse particule max
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Masse des particules maximal", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        nk_property_float(s_nk_ctx, "####", 0.1f, &g_gui_config.mass_max, 100.0f, 0.5f, 0.5f);
        nk_layout_row_end(s_nk_ctx);

        // masse particule min
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Masse des particules minimal", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        nk_property_float(s_nk_ctx, "#####", 0.01f, &g_gui_config.mass_min, 100.0f, 0.1f, 0.1f);
        nk_layout_row_end(s_nk_ctx);

        // loi de distribution
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        nk_label(s_nk_ctx, "Loi de generation des particules", NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 2);
        if (nk_option_label(s_nk_ctx, "Uniforme", g_gui_config.distribution_type == DIST_UNIFORM))
            g_gui_config.distribution_type = DIST_UNIFORM;
        if (nk_option_label(s_nk_ctx, "Normale", g_gui_config.distribution_type == DIST_NORMAL))
            g_gui_config.distribution_type = DIST_NORMAL;
		update_loi(e);

        // slider rayon intéraction
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char rp_lbl[64];
        snprintf(rp_lbl, sizeof(rp_lbl), "Rayon d'interaction : %.1f", g_gui_config.rp);
        nk_label(s_nk_ctx, rp_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float rp = g_gui_config.rp;
        nk_slider_float(s_nk_ctx, 0.0f, &rp, 10.0f, 0.1f);
        if (rp != g_gui_config.rp) {
            g_gui_config.rp = rp;
            update_rp(e);
        }

        gui_separator();

        /* ========================================
         *  SECTION SOURCES
         * ======================================== */

        nk_layout_row_dynamic(s_nk_ctx, 28, 1);
        nk_label(s_nk_ctx, "Sources", NK_TEXT_CENTERED);

        // nombre de sources actuelle (editable directement)
        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 28, 2);
        nk_layout_row_push(s_nk_ctx, 0.65f);
        nk_label(s_nk_ctx, "Nombre de sources actuelle", NK_TEXT_LEFT);
        nk_layout_row_push(s_nk_ctx, 0.35f);
        g_gui_config.ns = get_ns(e);
        int old_ns = g_gui_config.ns;
        nk_property_int(s_nk_ctx, "#NS", 0, &g_gui_config.ns, 1000, 1, 1);
        nk_layout_row_end(s_nk_ctx);

        if (g_gui_config.ns != old_ns) {
            while (get_ns(e) < g_gui_config.ns) {
                add_source(e);
            }
            while (get_ns(e) > g_gui_config.ns && get_ns(e) > 0) {
                delete_random_source(e);
            }
            g_gui_config.ns = get_ns(e);
        }

        // bouton + et - sources
        nk_layout_row_dynamic(s_nk_ctx, 35, 2);
        if (nk_button_label(s_nk_ctx, "Ajouter une source")) {
            g_gui_config.should_add_src = 1;
            add_source(e);
            g_gui_config.should_add_src = 0;
            g_gui_config.ns = get_ns(e);
        }
        if (nk_button_label(s_nk_ctx, "Supprimer une source")) {
            if (get_ns(e) > 0) {
                g_gui_config.should_remove_src = 1;
                delete_random_source(e);
                g_gui_config.should_remove_src = 0;
                g_gui_config.ns = get_ns(e);
            }
        }

        // slider intensitée sources
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char is_lbl[64];
        snprintf(is_lbl, sizeof(is_lbl), "Intensite des sources : %.1f", g_gui_config.is);
        nk_label(s_nk_ctx, is_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float is_val = g_gui_config.is;
        nk_slider_float(s_nk_ctx, -10.0f, &is_val, 10.0f, 0.1f);
        if (is_val != g_gui_config.is) {
            g_gui_config.is = is_val;
            update_is(e);
        }

        gui_separator();

        /* ========================================
         *  SECTION GRAPHISME
         * ======================================== */

        nk_layout_row_dynamic(s_nk_ctx, 28, 1);
        nk_label(s_nk_ctx, "Graphisme", NK_TEXT_CENTERED);

        // taille des particule
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char psz_lbl[64];
        snprintf(psz_lbl, sizeof(psz_lbl), "Taille des particules : %.1f%%", g_gui_config.particle_size);
        nk_label(s_nk_ctx, psz_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        nk_slider_float(s_nk_ctx, 0.0f, &g_gui_config.particle_size, 100.0f, 0.5f);
        // H.2 : appliquer la taille des particule au rendu (le scale de la géo)

        // taille des source
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char ssz_lbl[64];
        snprintf(ssz_lbl, sizeof(ssz_lbl), "Taille des sources : %.1f%%", g_gui_config.source_size);
        nk_label(s_nk_ctx, ssz_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        nk_slider_float(s_nk_ctx, 0.0f, &g_gui_config.source_size, 100.0f, 0.5f);
        // H.2 : appliquer la taille des sources au rendu

        // séléction de la skybox
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        nk_label(s_nk_ctx, "Skybox", NK_TEXT_CENTERED);

        // on utilise des radio buttons pour la skybox
        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        if (nk_option_label(s_nk_ctx, "Ciel jour", g_gui_config.skybox_id == SKYBOX_SKYVOID))
            g_gui_config.skybox_id = SKYBOX_SKYVOID;
        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        if (nk_option_label(s_nk_ctx, "Yokohama", g_gui_config.skybox_id == SKYBOX_YOKOHAMA))
            g_gui_config.skybox_id = SKYBOX_YOKOHAMA;
        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        if (nk_option_label(s_nk_ctx, "San Fransisco", g_gui_config.skybox_id == SKYBOX_SANFRANSISCO))
            g_gui_config.skybox_id = SKYBOX_SANFRANSISCO;
        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        if (nk_option_label(s_nk_ctx, "Powerlines", g_gui_config.skybox_id == SKYBOX_POWERLINES))
            g_gui_config.skybox_id = SKYBOX_POWERLINES;
        // H.2 : rechargé la texture skybox quand skybox_id change

        // intensitée lumiere ambiante
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char amb_lbl[64];
        snprintf(amb_lbl, sizeof(amb_lbl), "Intensite lumiere ambiante : %.0f%%", g_gui_config.ambient_light);
        nk_label(s_nk_ctx, amb_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        nk_slider_float(s_nk_ctx, 0.0f, &g_gui_config.ambient_light, 100.0f, 1.0f);
        // H.2 : passé ambient_light au shader de rendu

        // position de la lumière (lightPos)
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        nk_label(s_nk_ctx, "Position de la lumière (X, Y, Z)", NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 3);
        nk_property_float(s_nk_ctx, "#LX", -500.0f, &g_gui_config.light_pos[0], 500.0f, 1.0f, 1.0f);
        nk_property_float(s_nk_ctx, "#LY", -500.0f, &g_gui_config.light_pos[1], 500.0f, 1.0f, 1.0f);
        nk_property_float(s_nk_ctx, "#LZ", -500.0f, &g_gui_config.light_pos[2], 500.0f, 1.0f, 1.0f);

        // couleur de la lumière (lightColor)
        nk_layout_row_dynamic(s_nk_ctx, 5, 1);
        nk_spacing(s_nk_ctx, 1);

        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        nk_label(s_nk_ctx, "Couleur de la lumière (R, G, B)", NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 3);
        nk_property_float(s_nk_ctx, "#LCR", 0.0f, &g_gui_config.light_color[0], 1.0f, 0.01f, 0.01f);
        nk_property_float(s_nk_ctx, "#LCG", 0.0f, &g_gui_config.light_color[1], 1.0f, 0.01f, 0.01f);
        nk_property_float(s_nk_ctx, "#LCB", 0.0f, &g_gui_config.light_color[2], 1.0f, 0.01f, 0.01f);

        // selecteur interactif  couleur rgb
        struct nk_colorf col_f = {
            .r = g_gui_config.light_color[0],
            .g = g_gui_config.light_color[1],
            .b = g_gui_config.light_color[2],
            .a = 1.0f
        };
        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        if (nk_combo_begin_color(s_nk_ctx, nk_rgb_cf(col_f), nk_vec2(220, 200))) {
            nk_layout_row_dynamic(s_nk_ctx, 120, 1);
            col_f = nk_color_picker(s_nk_ctx, col_f, NK_RGB);
            g_gui_config.light_color[0] = col_f.r;
            g_gui_config.light_color[1] = col_f.g;
            g_gui_config.light_color[2] = col_f.b;
            nk_combo_end(s_nk_ctx);
        }

    }
    nk_end(s_nk_ctx);

    // --- FENETRE PERFORMANCES ---
    if (nk_begin(s_nk_ctx, "Performances", nk_rect(win_w - 320, 20, 300, 150),
                 NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE |
                 NK_WINDOW_MINIMIZABLE | NK_WINDOW_TITLE))
    {
        static double last_fps_time = 0.0;
        static int frames = 0;
        static float fps = 0.0f;
        
        double current_time = glfwGetTime();
        if (last_fps_time == 0.0) {
            last_fps_time = current_time;
        }
        frames++;
        if (current_time - last_fps_time >= 0.5) {
            fps = (float)frames / (float)(current_time - last_fps_time);
            frames = 0;
            last_fps_time = current_time;
        }

        nk_layout_row_begin(s_nk_ctx, NK_DYNAMIC, 30, 2);
        nk_layout_row_push(s_nk_ctx, 0.45f);
        char fps_lbl[64];
        snprintf(fps_lbl, sizeof(fps_lbl), "FPS : %.1f", fps);
        nk_label(s_nk_ctx, fps_lbl, NK_TEXT_LEFT);

        nk_layout_row_push(s_nk_ctx, 0.55f);
        nk_property_int(s_nk_ctx, "#Max FPS", 10, &g_gui_config.max_fps, 500, 5, 5);
        nk_layout_row_end(s_nk_ctx);

        // Temps de rendu en ms (non modifiable)
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char render_lbl[64];
        snprintf(render_lbl, sizeof(render_lbl), "Temps rendu : %.2f ms", g_gui_config.render_time);
        nk_label(s_nk_ctx, render_lbl, NK_TEXT_LEFT);

        // Temps de physique en ms (non modifiable)
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char phys_lbl[64];
        snprintf(phys_lbl, sizeof(phys_lbl), "Temps physique : %.2f ms", g_gui_config.physics_time);
        nk_label(s_nk_ctx, phys_lbl, NK_TEXT_LEFT);
    }
    nk_end(s_nk_ctx);

    nk_glfw3_render(&s_nk_glfw, NK_ANTI_ALIASING_ON, 512 * 1024, 128 * 1024);
}

void shutdown_gui(void)
{
    if (s_nk_ctx) {
        nk_glfw3_shutdown(&s_nk_glfw);
        s_nk_ctx = NULL;
    }
}
