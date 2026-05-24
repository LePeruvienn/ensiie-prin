#include "main.h"
#include "camera.h"

#define GLAD_GL_IMPLEMENTATION
#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: Refactoriser tout ça en un wrapper window.c et input.c
//       vvvvvvvv

GLFWwindow* window = NULL;
bool close_window = false;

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

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(640, 480, "My Title", NULL, NULL);

	if(window == NULL)
	{
		fprintf(stderr, "Failed to create GFLW window.\n");
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwSetWindowCloseCallback(window, window_close_callback);

	glfwMakeContextCurrent(window);
}

void init_glad()
{
	if (!gladLoadGL())
	{
		fprintf(stderr, "Failed to initialize glad.\n");
		glfwTerminate();
		exit(EXIT_FAILURE);
	}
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

// TODO :  Refactoriser cette fonction en un wrapper renderer.c
void render()
{
	glClearColor(1.f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
}

int main()
{
	path = "out";

	// Récupérations des entrée utilisateurs
	get_user_inputs(); // Ici le dt ne devrais pas être récupérer le dt n'est pas fixe !

	// Lancement du logiciel
	env e = create_environment(np, ns, rp, is, w, h, l, dt);

	// Création de la caméra
	float cx = (float)w / 2.0f;
	float cy = (float)l / 2.0f;
	float cz = (float)h / 2.0f;

	float dist = (w > l ? w : l) * 1.5f; // distance de recul de la caméra

	camera c = create_camera(cx, cy - dist, cz, cx, cy, cz, 60.0f);

	// Mise en place de la position des particules selon la loi
	set_particles_positions(e);
	set_sources_positions(e);

	init_window();
	init_glad();

	// glfwSwapInterval(1);

	while(!close_window)
	{
		// On devrais calculer le delta time de la frame suivante
		// Ensuite on déplace les particules en fonction du delta time récupérer
		// move_particules(e); // Pas bon ! ça devrais être move_particules(env e, float dt)

		// render(e) // Ici on devrais faire le rendu de l'environnement à l'état actuelle
		render();
		update_window();
	}

	free_camera(c);
	free_environment(e);

	exit(EXIT_SUCCESS);
}
