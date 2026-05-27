#include "renderer.h"
#include "logger.h"
#include "geometry.h"
#include "shader.h"
#include "batcher.h"
#include "camera.h"
#include "environment.h"
#include "texture.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdlib.h>

static geometry particule_geo = NULL;
static geometry borders_geo = NULL;
static geometry skybox_geo = NULL;

static texture skybox_texture = NULL;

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

	/* IN RENDER DEBUG MODE
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	*/


	init_shaders();

	particule_geo = create_sphere_geometry(1.5f, 10, 10);
	borders_geo = create_cube_geometry();
	skybox_geo = create_cube_geometry();

	const char* skybox_images[6] = {
		"assets/image/skybox/right.jpg",
		"assets/image/skybox/left.jpg",
		"assets/image/skybox/top.jpg",
		"assets/image/skybox/bottom.jpg",
		"assets/image/skybox/front.jpg",
		"assets/image/skybox/back.jpg"
	};

	skybox_texture = create_texture_skybox(skybox_images);
	
	particule_batcher = create_batcher(particule_geo, global_instancied_shader);
}

void draw_env(env e, camera c, unsigned int w, unsigned int h)
{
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

void draw_border(env e, camera c, unsigned int w, unsigned int h)
{
	bind_shader(global_default_shader);

	set_shader_camera(global_default_shader, c);
	set_shader_aspect_ratio(global_default_shader, (float) w / (float) h);
	
	float env_w = get_w(e);
	float env_h = get_h(e);
	float env_l = get_l(e);

	set_shader_model_pos(global_default_shader,
	                     env_w / 2.0f, env_h / 2.0f, env_l / 2.0f);

	set_shader_model_scale(global_default_shader,
	                       env_w, env_h, env_l);

	set_shader_model_color(global_default_shader, 255, 255, 255);

	bind_geometry(borders_geo);

	draw_geometry(borders_geo, GL_LINE_STRIP);

	unbind_geometry(borders_geo);
	unbind_shader();
}

void draw_skybox(camera c, unsigned int w, unsigned int h)
{
	bind_shader(global_skybox_shader);

	GLuint texture_unit = 0;
	bind_texture(skybox_texture, texture_unit);
	set_shader_texture_unit(global_skybox_shader, texture_unit);

	set_shader_camera(global_skybox_shader, c);
	set_shader_aspect_ratio(global_skybox_shader, (float) w / (float) h);

	set_shader_model_scale(global_skybox_shader,
	                       50.f, 50.f, 50.f);


	bind_geometry(borders_geo);

	draw_geometry(borders_geo, GL_TRIANGLES);

	unbind_geometry(borders_geo);
	unbind_shader();

	glClear(GL_DEPTH_BUFFER_BIT);
}

void clear_screen()
{
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void render(env e, camera c, unsigned int w, unsigned int h)
{
	clear_screen();

	draw_skybox(c, w, h);

	draw_env(e, c, w, h);

	draw_border(e, c, w, h);
}
