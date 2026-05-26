#include "renderer.h"
#include "logger.h"
#include "geometry.h"
#include "shader.h"
#include "batcher.h"
#include "camera.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdlib.h>

static geometry g = NULL;

static batcher particule_batcher = NULL;

void init_renderer()
{
	if (!gladLoadGL())
	{
		LOG_ERROR("Failed to initialize glad.");
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	// glViewport(0, 0, 640, 480);

	// Pour que l'alpha soit prit en compte
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);

	init_shaders();

	g = create_cube_geometry();
	
	particule_batcher = create_batcher(g, global_instancied_shader);
}

void clear_screen()
{
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void render(env e, camera c, unsigned int w, unsigned int h)
{
	clear_screen();

	begin_batch(particule_batcher);

	int np = get_np(e);
		
	for (int i = 0; i < np; ++i)
	{
		particule p = get_particule(e, i);
		batch_particule(particule_batcher, p);
	}

	int ns = get_ns(e);
		
	for (int i = 0; i < ns; ++i)
	{
		source s = get_source(e, i);
		batch_source(particule_batcher, s);
	}

	batch_bind(particule_batcher);

	shader batcher_shader = get_batcher_shader(particule_batcher);

	set_shader_camera(batcher_shader, c);
	set_shader_aspect_ratio(batcher_shader, (float) w / (float) h);

	batch_draw(particule_batcher);
	batch_unbind(particule_batcher);
}
