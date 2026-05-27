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
static geometry source_geo = NULL;

static geometry borders_geo = NULL;
static geometry skybox_geo = NULL;

static texture skybox_texture = NULL;

static batcher particule_batcher = NULL;
static batcher source_batcher = NULL;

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

	// For antialisaing
	glEnable(GL_MULTISAMPLE);
	// Do not render back faces
	glEnable(GL_CULL_FACE);

	glEnable(GL_DEPTH_TEST);

	/* IN RENDER DEBUG MODE
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	*/


	init_shaders();

	particule_geo = create_sphere_geometry(1.5f, 25, 25);
	source_geo = create_cube_geometry();

	borders_geo = create_cube_geometry();
	skybox_geo = create_cube_geometry();

	// SKY VOID
	const char* skybox_images[6] = {
		"assets/image/skybox/skyvoid/right.jpg",
		"assets/image/skybox/skyvoid/left.jpg",
		"assets/image/skybox/skyvoid/top.jpg",
		"assets/image/skybox/skyvoid/bottom.jpg",
		"assets/image/skybox/skyvoid/front.jpg",
		"assets/image/skybox/skyvoid/back.jpg"
	};

	/*
	// YOKOHAMA
	const char* skybox_images[6] = {
		"assets/image/skybox/yokohama/posx.jpg",
		"assets/image/skybox/yokohama/negx.jpg",
		"assets/image/skybox/yokohama/posy.jpg",
		"assets/image/skybox/yokohama/negy.jpg",
		"assets/image/skybox/yokohama/negz.jpg",
		"assets/image/skybox/yokohama/posz.jpg"
	};
	*/

	/* SAN FRANSISCO
	const char* skybox_images[6] = {
		"assets/image/skybox/sanfransisco/posx.jpg",
		"assets/image/skybox/sanfransisco/negx.jpg",
		"assets/image/skybox/sanfransisco/posy.jpg",
		"assets/image/skybox/sanfransisco/negy.jpg",
		"assets/image/skybox/sanfransisco/negz.jpg",
		"assets/image/skybox/sanfransisco/posz.jpg"
	};
	*/

	/*
	// POWERLINES
	const char* skybox_images[6] = {
		"assets/image/skybox/powerlines/posx.jpg",
		"assets/image/skybox/powerlines/negx.jpg",
		"assets/image/skybox/powerlines/posy.jpg",
		"assets/image/skybox/powerlines/negy.jpg",
		"assets/image/skybox/powerlines/negz.jpg",
		"assets/image/skybox/powerlines/posz.jpg"
	};
	*/

	skybox_texture = create_texture_skybox(skybox_images);
	
	particule_batcher = create_batcher(particule_geo, global_particle_shader);
	source_batcher = create_batcher(source_geo, global_source_shader);
}

void draw_particles(env e, camera c, unsigned int w, unsigned int h)
{
	begin_batch(particule_batcher);

	int np = get_np(e);
		
	for (int i = 0; i < np; ++i)
	{
		particule p = get_particule(e, i);
		batch_particule(particule_batcher, p);
	}

	batch_bind(particule_batcher);

	shader batcher_shader = get_batcher_shader(particule_batcher);

	set_shader_camera(batcher_shader, c);
	set_shader_aspect_ratio(batcher_shader, (float) w / (float) h);

	batch_draw(particule_batcher);
	batch_unbind(particule_batcher);
}

void draw_sources(env e, camera c, unsigned int w, unsigned int h)
{
	begin_batch(source_batcher);

	int ns = get_ns(e);
		
	for (int i = 0; i < ns; ++i)
	{
		source s = get_source(e, i);
		batch_source(source_batcher, s);
	}

	batch_bind(source_batcher);

	shader batcher_shader = get_batcher_shader(source_batcher);

	set_shader_camera(batcher_shader, c);
	set_shader_aspect_ratio(batcher_shader, (float) w / (float) h);

	batch_draw(source_batcher);
	batch_unbind(source_batcher);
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

	draw_particles(e, c, w, h);
	draw_sources(e, c, w, h);

	draw_border(e, c, w, h);
}
