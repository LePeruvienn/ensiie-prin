#include "window.h"
#include "logger.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdlib.h>

struct window_s {
	GLFWwindow* handle;
	int width;
	int height;
};

// Callback natif GLFW déclenché lors du redimensionnement
static void framebuffer_size_callback(GLFWwindow* handle, int width, int height)
{
	glViewport(0, 0, width, height);
	
	window w = (window)glfwGetWindowUserPointer(handle);
	if (w) {
		w->width = width;
		w->height = height;
	}
}

window create_window(int width, int height, const char* title)
{
	if (!glfwInit()) {
		LOG_ERROR("Failed to initialize GLFW.");
		exit(EXIT_FAILURE);
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_SAMPLES, 4); 

	window w = malloc(sizeof(struct window_s));
	if (!w) return NULL;

	w->width = width;
	w->height = height;
	w->handle = glfwCreateWindow(width, height, title, NULL, NULL);

	if (w->handle == NULL) {
		LOG_ERROR("Failed to create GLFW window.");
		free(w);
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(w->handle);
	glfwSetWindowUserPointer(w->handle, w);
	glfwSetFramebufferSizeCallback(w->handle, framebuffer_size_callback);
	glfwSwapInterval(1); // V-Sync activé

	return w;
}

void free_window(window w)
{
	if (!w) return;
	if (w->handle) glfwDestroyWindow(w->handle);
	free(w);
	glfwTerminate();
}

bool window_should_close(window w) { return glfwWindowShouldClose(w->handle); }
void window_update_events(window w) { glfwSwapBuffers(w->handle); glfwPollEvents(); }
void window_wait_events(window w, double timeout) { (void)w; glfwWaitEventsTimeout(timeout); }
int window_get_width(window w) { return w->width; }
int window_get_height(window w) { return w->height; }
float window_get_time(window w) { (void)w; return (float)glfwGetTime(); }
void* window_get_native_handle(window w) { return w->handle; }

void window_get_framebuffer_size(window w, int* width, int* height) {
    if (w && w->handle) {
        glfwGetFramebufferSize(w->handle, width, height);
    }
}