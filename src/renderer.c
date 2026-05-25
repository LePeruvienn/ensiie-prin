#include "renderer.h"
#include "logger.h"
#include "geometry.h"
#include "shader.h"
#include "batcher.h"
#include "camera.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdlib.h>

// Variable uniform de la caméra
static GLuint U_LOC_CAMERA_POSITION = 0;
static GLuint U_LOC_CAMERA_TARGET   = 0;
static GLuint U_LOC_CAMERA_FOV      = 0;
static GLuint U_LOC_ASPECT_RATIO    = 0;

static geometry g = NULL;
static GLuint shader_program = 0;

static batcher particule_batcher = NULL;

void init_uniform(GLuint program)
{
	U_LOC_CAMERA_POSITION = glGetUniformLocation(program, "uCameraPosition");
	U_LOC_CAMERA_TARGET   = glGetUniformLocation(program, "uCameraTarget");
	U_LOC_CAMERA_FOV      = glGetUniformLocation(program, "uCameraFOV");
	U_LOC_ASPECT_RATIO    = glGetUniformLocation(program, "uAspectRatio");
}

void update_uniform(camera c, unsigned int w, unsigned int h)
{
	vec pos    = camera_get_position(c);
	vec target = camera_get_target(c);
	float fov  = camera_get_fov(c);

	float aspectRatio = (float) w / (float) h;

	glUniform3f(U_LOC_CAMERA_POSITION,
	            vec_get_x(pos),
	            vec_get_y(pos),
	            vec_get_z(pos));

	glUniform3f(U_LOC_CAMERA_TARGET,
	            vec_get_x(target),
	            vec_get_y(target),
	            vec_get_z(target));

	glUniform1f(U_LOC_CAMERA_FOV, fov);
	
	glUniform1f(U_LOC_ASPECT_RATIO, aspectRatio);
}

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
	shader_program = get_shader_program(DEFAULT_SHADER_PROGRAM);

	init_uniform(shader_program);
	
	particule_batcher = create_batcher(g, shader_program);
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

	update_uniform(c, w, h);

	batch_draw(particule_batcher);
	batch_unbind(particule_batcher);
}
