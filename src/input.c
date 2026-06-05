#include "input.h"
#include <GLFW/glfw3.h>
#include <stdlib.h>

struct input_s {
	GLFWwindow* glfw_window;
};

input create_input(window w)
{
	input in = malloc(sizeof(struct input_s));
	if (!in) return NULL;
	in->glfw_window = (GLFWwindow*)window_get_native_handle(w);
	return in;
}

void free_input(input in)
{
	if (in) free(in);
}

void update_input(input in)
{
	(void)in;
}

bool input_avance(input in)  { return glfwGetKey(in->glfw_window, GLFW_KEY_W) == GLFW_PRESS; }
bool input_recul(input in)   { return glfwGetKey(in->glfw_window, GLFW_KEY_S) == GLFW_PRESS; }
bool input_gauche(input in)  { return glfwGetKey(in->glfw_window, GLFW_KEY_A) == GLFW_PRESS; }
bool input_droite(input in)  { return glfwGetKey(in->glfw_window, GLFW_KEY_D) == GLFW_PRESS; }
bool input_monte(input in)   { return glfwGetKey(in->glfw_window, GLFW_KEY_SPACE) == GLFW_PRESS; }
bool input_descend(input in) { return glfwGetKey(in->glfw_window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS; }

bool input_tourne_gauche(input in) { return glfwGetKey(in->glfw_window, GLFW_KEY_LEFT) == GLFW_PRESS; }
bool input_tourne_droite(input in) { return glfwGetKey(in->glfw_window, GLFW_KEY_RIGHT) == GLFW_PRESS; }
bool input_tourne_haut(input in)   { return glfwGetKey(in->glfw_window, GLFW_KEY_UP) == GLFW_PRESS; }
bool input_tourne_bas(input in)    { return glfwGetKey(in->glfw_window, GLFW_KEY_DOWN) == GLFW_PRESS; }