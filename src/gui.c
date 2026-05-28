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
#include <GLFW/glfw3.h>
#include "nuklear.h"
#include "nuklear_glfw_gl3.h"

#include "gui.h"
#include <stdio.h>

// variable global — on la partage avec main.c via extern
gui_config_t g_gui_config = {
    .np = 0,
    .ns = 0,
    .rp = 0.0f,
    .is = 0.0f,
    .time_factor = 1.0f,
    .should_reset = 0,
    .should_add_part = 0,
    .should_remove_part = 0
};

static struct nk_glfw s_nk_glfw;
static struct nk_context *s_nk_ctx = NULL;

/*
 * Theme sombre pour que ça soit un peu plus joli
 * que le theme par defaut de nuklear
 */
static void set_theme(struct nk_context *ctx)
{
    struct nk_color table[NK_COLOR_COUNT];

    // couleurs de base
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
    s_nk_ctx = nk_glfw3_init(&s_nk_glfw, window, NK_GLFW3_DEFAULT);

    // on charge la font par defaut c'est sufisant
    struct nk_font_atlas *atlas;
    nk_glfw3_font_stash_begin(&s_nk_glfw, &atlas);
    nk_glfw3_font_stash_end(&s_nk_glfw);

    set_theme(s_nk_ctx);
}

void render_gui(env e)
{
    if (!s_nk_ctx || !e) return;

    // premier frame : on recupère les valeurs de l'env
    if (g_gui_config.np == 0) {
        g_gui_config.np = get_np(e);
        g_gui_config.ns = get_ns(e);
        g_gui_config.rp = get_rp(e);
        g_gui_config.is = get_is(e);
    }

    nk_glfw3_new_frame(&s_nk_glfw);

    // on récupere la taille de la fenetre pour adapter le panel
    int win_w, win_h;
    glfwGetWindowSize(s_nk_glfw.win, &win_w, &win_h);

    int panel_w = (int)(win_w * 0.28f);
    if (panel_w < 280) panel_w = 280;
    if (panel_w > 400) panel_w = 400;

    int panel_h = (int)(win_h * 0.85f);
    if (panel_h < 480) panel_h = 480;
    if (panel_h > 850) panel_h = 850;

    if (nk_begin(s_nk_ctx, "Controle Simulation", nk_rect(20, 20, panel_w, panel_h),
                 NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE |
                 NK_WINDOW_MINIMIZABLE | NK_WINDOW_TITLE))
    {
        // ---- SECTION SIMULATION ----

        nk_layout_row_dynamic(s_nk_ctx, 32, 1);
        nk_label(s_nk_ctx, "=== CONTROLE SIMULATION ===", NK_TEXT_CENTERED);

        // bouton reset
        nk_layout_row_dynamic(s_nk_ctx, 35, 1);
        if (nk_button_label(s_nk_ctx, "Relancer la simulation")) {
            g_gui_config.should_reset = 1;
            // H.4 : checker should_reset dans la boucle, reset l'env puis remettre a 0
        }

        // slider vitesse du temps
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char time_lbl[64];
        snprintf(time_lbl, sizeof(time_lbl), "Vitesse : %.2fx", g_gui_config.time_factor);
        nk_label(s_nk_ctx, time_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float tf = g_gui_config.time_factor;
        nk_slider_float(s_nk_ctx, 0.1f, &tf, 5.0f, 0.05f);
        if (tf != g_gui_config.time_factor) {
            g_gui_config.time_factor = tf;
            // H.4 : multiplier dt par g_gui_config.time_factor
        }

        // espace
        nk_layout_row_dynamic(s_nk_ctx, 12, 1);
        nk_label(s_nk_ctx, "", NK_TEXT_LEFT);

        // ---- SECTION PARTICULES ----

        nk_layout_row_dynamic(s_nk_ctx, 32, 1);
        nk_label(s_nk_ctx, "=== PARTICULES ===", NK_TEXT_CENTERED);

        // affichage nombre de particules
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char p_lbl[64];
        snprintf(p_lbl, sizeof(p_lbl), "Particules : %d", get_np(e));
        nk_label(s_nk_ctx, p_lbl, NK_TEXT_LEFT);

        // boutons + et - particules
        nk_layout_row_dynamic(s_nk_ctx, 35, 2);
        if (nk_button_label(s_nk_ctx, "+ Particule")) {
            g_gui_config.should_add_part = 1;
            // H.4 : ajouter une particule puis remettre should_add_part a 0
        }
        if (nk_button_label(s_nk_ctx, "- Particule")) {
            if (get_np(e) > 0) {
                g_gui_config.should_remove_part = 1;
                // H.4 : suprimmer une particule puis remettre should_remove_part a 0
            }
        }

        // slider rayon interaction
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char rp_lbl[64];
        snprintf(rp_lbl, sizeof(rp_lbl), "Rayon (rp) : %.2f", g_gui_config.rp);
        nk_label(s_nk_ctx, rp_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float rp = g_gui_config.rp;
        nk_slider_float(s_nk_ctx, 0.0f, &rp, 100.0f, 0.5f);
        if (rp != g_gui_config.rp) {
            g_gui_config.rp = rp;
            // H.4 : modifier rp dans l'env pour changer les forces
        }

        // espace
        nk_layout_row_dynamic(s_nk_ctx, 12, 1);
        nk_label(s_nk_ctx, "", NK_TEXT_LEFT);

        // ---- SECTION SOURCES ----

        nk_layout_row_dynamic(s_nk_ctx, 32, 1);
        nk_label(s_nk_ctx, "=== SOURCES ===", NK_TEXT_CENTERED);

        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char s_lbl[64];
        snprintf(s_lbl, sizeof(s_lbl), "Sources : %d", get_ns(e));
        nk_label(s_nk_ctx, s_lbl, NK_TEXT_LEFT);

        // slider intensité sources
        nk_layout_row_dynamic(s_nk_ctx, 22, 1);
        char is_lbl[64];
        snprintf(is_lbl, sizeof(is_lbl), "Intensite (is) : %.1f", g_gui_config.is);
        nk_label(s_nk_ctx, is_lbl, NK_TEXT_LEFT);

        nk_layout_row_dynamic(s_nk_ctx, 25, 1);
        float is = g_gui_config.is;
        nk_slider_float(s_nk_ctx, 0.0f, &is, 1500.0f, 10.0f);
        if (is != g_gui_config.is) {
            g_gui_config.is = is;
            // H.4 : modifier is dans l'env pour changer l'attraction
        }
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
