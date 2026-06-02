#include "camera.h"
#include "renderer.h"
#include "gui.h"
#include "environment.h"
#include "window.h"
#include "input.h"
#include "interface.h"

#include "glad/glad.h"
#include <stdlib.h>
#include <stdbool.h>

int main()
{
	// Récupérations des entrées initiales de configuration
	user_config conf = get_user_config();

	// Lancement de l'environnement physique
	env e = create_environment(conf.np, conf.ns,
	                           conf.rp, conf.is,
	                           conf.w, conf.h, conf.l,
	                           conf.dt, conf.loi);

	// 1. CRÉATION DE LA FENÊTRE VIA L'ABSTRACTION
	window win = create_window(1200, 960, "PRIN - Moteur de Particules 3D");
	
	// 2. INITIALISATION DES ENTRÉES
	input in = create_input(win);

	// Initialisation du renderer et du GUI
	init_renderer(); 
	init_gui(window_get_native_handle(win)); 

	// Création de la caméra
	float cx = (float) conf.w / 2.0f;
	float cy = (float) conf.l / 2.0f;
	float cz = (float) conf.h / 2.0f;
	float dist = (conf.w > conf.l ? conf.w : conf.l) * 1.5f;

	camera c = create_camera(cx, cy, cz - dist, cx, cy, cz,
	                  60.f, 0.1f, 1000.f,
	                  window_get_width(win), window_get_height(win));

	set_particles_positions(e);
	set_sources_positions(e);

	float last_time = window_get_time(win);

	// BOUCLE PRINCIPALE DE L'APPLICATION
	while(!window_should_close(win))
	{
		float start = window_get_time(win);
		float dt_frame = start - last_time;
		last_time = start;

		// ÉTAPE 1 : Récupération des entrées utilisateurs
		update_input(in);

		// Gestion fluide des déplacements caméra 
		float camera_speed = 15.0f * dt_frame; 
		float rotation_speed = 2.0f * dt_frame;
		
		float dx = 0.0f, dy = 0.0f, dz = 0.0f;
		float dyaw = 0.0f, dpitch = 0.0f;

		if (input_avance(in))  dz += camera_speed;
		if (input_recul(in))   dz -= camera_speed;
		if (input_gauche(in))  dx -= camera_speed;
		if (input_droite(in))  dx += camera_speed;
		if (input_monte(in))   dy += camera_speed;
		if (input_descend(in)) dy -= camera_speed;

		if (input_tourne_gauche(in)) dyaw -= rotation_speed;
		if (input_tourne_droite(in)) dyaw += rotation_speed;
		if (input_tourne_haut(in))   dpitch += rotation_speed;
		if (input_tourne_bas(in))    dpitch -= rotation_speed;

		if (dx != 0.0f || dy != 0.0f || dz != 0.0f) camera_translate(c, dx, dy, dz);
		if (dyaw != 0.0f || dpitch != 0.0f)          camera_rotate(c, dyaw, dpitch);

		// Pour garder le bon ratio meme si resize (compatible ecran 2k ect...)
		int fb_w, fb_h;
		window_get_framebuffer_size(win, &fb_w, &fb_h);

		// On protège contre une division par zéro si la fenêtre est minimisée
		if (fb_h > 0) {
			set_camera_aspect(c, fb_w, fb_h);
			glViewport(0, 0, fb_w, fb_h);
		}

		// ÉTAPE 2 : Mise à jour de l'environnement
		float physic_start_time = window_get_time(win) * 1000.f;
		move_particules(e, dt_frame);
		float physic_end_time = window_get_time(win) * 1000.f;

		// ÉTAPE 3 : Rendu de l'environnement et de l'interface GUI
		float render_start_time = window_get_time(win) * 1000.f;
		render(e, c);
		float render_end_time = window_get_time(win) * 1000.f;

		g_gui_config.render_time = render_end_time - render_start_time;
		g_gui_config.physics_time = physic_end_time - physic_start_time;

		render_gui(e); 

		// ÉTAPE 4 : Mise à jour de la fenêtre (Mise à jour du contexte + Events)
		window_update_events(win);

		// Limitation des FPS
		double frame_time = 1.f / g_gui_config.max_fps;
		double elapsed = window_get_time(win) - start;
		double remaining = frame_time - elapsed;

		if (remaining > 0.f)
		{
			window_wait_events(win, remaining);
		}
	}

	// NETTOYAGE COMPLET
	free_input(in);
	free_camera(c);
	free_environment(e);

	shutdown_gui();
	shutdown_renderer();

	free_window(win);

	exit(EXIT_SUCCESS);
}
