#include "main.h"
#include "camera.h"
#include "renderer.h"
#include "gui.h"
#include "environment.h"

#define GLAD_GL_IMPLEMENTATION
#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: Refactoriser tout ça en un wrapper window.c et input.c
//       vvvvvvvv

const unsigned int window_width = 1200;
const unsigned int window_height = 960;

GLFWwindow* window = NULL;
bool close_window = false;

camera c = NULL;

// Pas prendre en example ce que je fais la c'est pas fou
void key_callback(GLFWwindow* /*window*/, int key, int /*scancode*/, int action, int /*mods*/)
{
	float speed = 5.f;

	float dx = 0.0f;
	float dy = 0.0f;
	float dz = 0.0f;

	float dyaw = 0.0f;
	float dpitch = 0.0f;

	if (key == GLFW_KEY_W && action == GLFW_PRESS) dz += speed;
	if (key == GLFW_KEY_A && action == GLFW_PRESS) dx -= speed;

	if (key == GLFW_KEY_S && action == GLFW_PRESS) dz -= speed;
	if (key == GLFW_KEY_D && action == GLFW_PRESS) dx += speed;

	if (key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS) dy -= speed;
	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) dy += speed;

	if (key == GLFW_KEY_LEFT && action == GLFW_PRESS) dyaw -= 0.1;
	if (key == GLFW_KEY_RIGHT && action == GLFW_PRESS) dyaw += 0.1;

	if (key == GLFW_KEY_UP && action == GLFW_PRESS) dpitch += 0.1;
	if (key == GLFW_KEY_DOWN && action == GLFW_PRESS) dpitch -= 0.1;

	camera_rotate(c, dyaw, dpitch);
	camera_translate(c, dx, dy, dz);
}

// Callback combiné pour que le clavier marche avec Nuklear ET la caméra
void combined_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	key_callback(window, key, scancode, action, mods);
	nk_glfw3_key_callback(window, key, scancode, action, mods);
}
void window_close_callback(GLFWwindow* window)
{
	glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void error_callback(int error, const char* description)
{
	fprintf(stderr, "Error %d: %s.\n", error, description);
}

void init_window()
{
	glfwSetErrorCallback(error_callback);

	if(!glfwInit())
	{
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	// Open GL context setup
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// For antialisaing
	glfwWindowHint(GLFW_SAMPLES, 4); 

	window = glfwCreateWindow(window_width, window_height, "My Title", NULL, NULL);

	if(window == NULL)
	{
		fprintf(stderr, "Failed to create GFLW window.\n");
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwSetWindowCloseCallback(window, window_close_callback);
	glfwSetKeyCallback(window, combined_key_callback);
	glfwSetCharCallback(window, nk_glfw3_char_callback);
	glfwSetScrollCallback(window, nk_gflw3_scroll_callback);
	glfwSetMouseButtonCallback(window, nk_glfw3_mouse_button_callback);

	glfwMakeContextCurrent(window);

	// Sync le frame rate de l'écran au FPS (V SYNC)
	glfwSwapInterval(1);
}

void update_window()
{
	glfwSwapBuffers(window);
	glfwPollEvents();

	close_window = glfwWindowShouldClose(window);
}

void free_window()
{
	glfwDestroyWindow(window);
}

// TODO: ^^^^^^^^^^^^^^^^
//       Refactoriser tout ça en un wrapper window.c et input.c

int main()
{
	path = "out";

	// Récupérations des entrée utilisateurs
	get_user_inputs(); // Ici le dt ne devrais pas être récupérer le dt n'est pas fixe !

	// Lancement du logiciel
	env e = create_environment(np, ns, rp, is, w, h, l, dt, loi);

	// Création de la caméra
	float cx = (float)w / 2.0f;
	float cy = (float)l / 2.0f;
	float cz = (float)h / 2.0f;

	float dist = (w > l ? w : l) * 1.5f; // distance de recul de la caméra

	float fov = 60.f;
	float near = 0.1f;
	float far = 1000.f;

	c = create_camera(cx, cy, cz - dist, cx, cy, cz,
	                  fov, near, far,
	                  window_width, window_height);

	// Mise en place de la position des particules selon la loi
	set_particles_positions(e);
	set_sources_positions(e);

	init_window();
	init_renderer(); // IMPORTANT: a faire après init_window !!! et pas avant !!
	init_gui(window); // Init interface Nuklear

	// Est ce qu'on fait un truc avec DeltaTime ?
	float last_time = glfwGetTime();

	// TODO: Rajouter dans les inputs max_fps en paramêtre
	float max_fps = 60.f;
	float frame_time = 1.f / max_fps;

	// boucle principale de l'application
	// Elle doit se dérouler en 4 étapes
	// 1. Récupération des entrée utilisateurs
	// 2. Mise à jour de l'environment (physique, déplacement, ...)
	// 3. Rendu du l'environment
	// 4. Mise à jour de la fenêtre
	while(!close_window)
	{
		float start = glfwGetTime();

		// Est ce qu'on fait un truc avec DeltaTime ?
		float dt = start - last_time;
		last_time = start;

		// ave dt ? en vrai jsp si c'est mieux : 
		move_particules(e, dt);
		//move_particules(e); 

		render(e, c);
		render_gui(e); // Rendu du panneau de controle Nuklear
		update_window();

		// Limite les FPS
		double elapsed = glfwGetTime() - start;
		double remaining = frame_time - elapsed;

		// on attend avant de gen la frame suivante si besoin
		if (remaining > 0.f)
		{
			glfwWaitEventsTimeout(remaining);
		}
	}

	free_camera(c);
	free_environment(e);
	shutdown_gui(); // Libération Nuklear

	exit(EXIT_SUCCESS);
}
