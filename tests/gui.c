#include "main.h"

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

// Formatting color depending of OS colors encoding
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    #define COLOR_WHITE 0xFFFFFFFF
    #define COLOR_BLACK 0x000000FF
    #define COLOR_RED   0xFF0000FF
    #define COLOR_GREEN 0x00FF00FF
    #define COLOR_BLUE  0x0000FFFF
#else
    #define COLOR_WHITE 0xFFFFFFFF
    #define COLOR_BLACK 0xFF000000
    #define COLOR_RED   0xFF0000FF
    #define COLOR_GREEN 0xFF00FF00
    #define COLOR_BLUE  0xFFFF0000
#endif

#define GUI_WINDOW_WIDTH 800
#define GUI_WINDOW_HEIGHT 600

SDL_Window* gui_window = NULL;
SDL_Surface* gui_surface = NULL;

uint32_t gui_frame_buffer[GUI_WINDOW_WIDTH * GUI_WINDOW_HEIGHT];

bool gui_keep_running = true;

env gui_env = NULL;

void draw_pixel(int x, int y, uint32_t color)
{
	size_t index = y * GUI_WINDOW_WIDTH + x;

	if (index >= GUI_WINDOW_WIDTH * GUI_WINDOW_HEIGHT)
	{
		return;
	}

	gui_frame_buffer[index] = color;
}

void draw_square(int origin_x, int origin_y, int size, uint32_t color)
{
	int len = size / 2;

	int start_x = origin_x - len;
	int end_x = origin_x + len;

	int start_y = origin_y - len;
	int end_y = origin_y + len;

	if (start_x < 0) start_x = 0;
	if (end_x >= GUI_WINDOW_WIDTH) end_x = GUI_WINDOW_WIDTH - 1;
	if (start_y < 0) start_y = 0;
	if (end_y >= GUI_WINDOW_HEIGHT) end_y = GUI_WINDOW_HEIGHT - 1;

	for (int y = start_y; y < end_y; ++y)
	{
		for (int x = start_x; x < end_x; ++x)
		{
			draw_pixel(x, y, color);
		}
	}

	draw_pixel(origin_x, origin_y, color);
}

void render(env e)
{
	for (size_t i = 0; i < GUI_WINDOW_WIDTH * GUI_WINDOW_HEIGHT; ++i)
	{
		// gui_frame_buffer[i] = 0xFFFFFFFF;
		gui_frame_buffer[i] = COLOR_BLACK;
	}

	for (int i = 0; i < np; i++)
	{
		particule p = get_particule(e, i);

		int x = (get_x(p) / w) * (GUI_WINDOW_WIDTH - 1); // normalisation des coordonnees (car dim env != dim img)
		int y = (get_y(p) / h) * (GUI_WINDOW_HEIGHT - 1);

		if (x < 0) x = 0;
		if (x >= GUI_WINDOW_WIDTH) x = GUI_WINDOW_WIDTH - 1; // securite supplementaire si arrondi bizarre des floats
		if (y < 0) y = 0;
		if (y >= GUI_WINDOW_HEIGHT) y = GUI_WINDOW_HEIGHT - 1;

		draw_square(x, y, 5, COLOR_RED);
	}

	for (int i = 0; i < ns; i++)
	{
		source s = get_source(e, i);

		int x = (get_source_x(s) / w) * (GUI_WINDOW_WIDTH - 1); // normalisation des coordonnees (car dim env != dim img)
		int y = (get_source_y(s) / h) * (GUI_WINDOW_HEIGHT - 1);

		if (x < 0) x = 0;
		if (x >= GUI_WINDOW_WIDTH) x = GUI_WINDOW_WIDTH - 1; // securite supplementaire si arrondi bizarre des floats
		if (y < 0) y = 0;
		if (y >= GUI_WINDOW_HEIGHT) y = GUI_WINDOW_HEIGHT - 1;

		draw_square(x, y, 10, COLOR_BLUE);
	}
}

void update_gui()
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{

		memcpy(gui_surface->pixels, gui_frame_buffer, GUI_WINDOW_WIDTH * GUI_WINDOW_HEIGHT * sizeof(uint32_t));
		SDL_UpdateWindowSurface(gui_window);
	}
}

void update_gui_input()
{
	bool wait_input = true;

	while(wait_input)
	{
		SDL_Event event;

		if (SDL_WaitEvent(&event))
		{
			if (event.type == SDL_QUIT)
			{
				gui_keep_running = false;
				return;
			}

			if (event.type == SDL_KEYDOWN)
			{
				wait_input = false;
			}
		}
	}

	move_particules(gui_env);
}

int main()
{
	path = "out";

	// Récupérations des entrée utilisateurs
	get_user_inputs();

	// Lancement du logiciel
	gui_env = create_environment(np, ns, rp, is, w, h, l, dt);

	// Mise en place de la position des particules selon la loi
	set_particles_positions(gui_env);
	set_sources_positions(gui_env);

	gui_window = SDL_CreateWindow("Particle GUI", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, GUI_WINDOW_WIDTH, GUI_WINDOW_HEIGHT, 0);
	gui_surface = SDL_GetWindowSurface(gui_window);

	while(gui_keep_running)
	{
		render(gui_env);
		update_gui();
		update_gui_input();
	}

	SDL_DestroyWindowSurface(gui_window);
	SDL_DestroyWindow(gui_window);

	// Terminaison
	free_environment(gui_env);

	return 0;
}
