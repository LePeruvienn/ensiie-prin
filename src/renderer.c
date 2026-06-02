#include "renderer.h"
#include "logger.h"
#include "geometry.h"
#include "shader.h"
#include "batcher.h"
#include "camera.h"
#include "environment.h"
#include "texture.h"
#include "gui.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdlib.h>

static geometry particule_geo = NULL;
static geometry source_geo = NULL;

static geometry borders_geo = NULL;
static geometry skybox_geo = NULL;

static batcher particule_batcher = NULL;
static batcher source_batcher = NULL;

static GLint skybox_texture_unit = 0;

static void update_skybox_texture()
{
	texture skybox_texture = get_global_texture_from_gui();
	bind_texture(skybox_texture, skybox_texture_unit);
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

	// For antialisaing
	glEnable(GL_MULTISAMPLE);

	/* IN RENDER DEBUG MODE
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	*/

	create_global_shaders();
	create_global_textures();

	particule_geo = create_sphere_geometry(1.5f, 25, 25);
	source_geo = create_cube_geometry();

	borders_geo = create_cube_geometry();
	skybox_geo = create_cube_geometry();
	
	particule_batcher = create_batcher(particule_geo, global_particle_shader);
	source_batcher = create_batcher(source_geo, global_source_shader);
}

void draw_particles(env e, camera c)
{
	// Enabled depth buffer and culling for particules
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	begin_batch(particule_batcher);

	int np = get_np(e);
		
	for (int i = 0; i < np; ++i)
	{
		particule p = get_particule(e, i);
		batch_particule(particule_batcher, p);
	}

	batch_bind(particule_batcher);

	shader batcher_shader = get_batcher_shader(particule_batcher);

	set_shader_texture_unit(batcher_shader, skybox_texture_unit);

	set_shader_camera(batcher_shader, c);

	float scale = g_gui_config.particle_size / 100.f;

	set_shader_model_scale(batcher_shader, scale, scale, scale);

	float ambient_strength = g_gui_config.ambient_light / 100.f;
	float* light_pos = g_gui_config.light_pos;
	float* light_color = g_gui_config.light_color;

	set_shader_lighting(batcher_shader, ambient_strength, light_pos, light_color);

	batch_draw(particule_batcher);
	batch_unbind(particule_batcher);
}

void draw_sources(env e, camera c)
{
	// We want to cull face, but not have depth buffer,
	// so sources are always visible if draw after particules
	glEnable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);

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

	float scale = g_gui_config.source_size / 100.f;

	set_shader_model_scale(batcher_shader, scale, scale, scale);

	batch_draw(source_batcher);
	batch_unbind(source_batcher);
}

void draw_border(env e, camera c)
{
	// Border should be redered like a normal element
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	bind_shader(global_default_shader);

	set_shader_camera(global_default_shader, c);
	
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

void draw_skybox(camera c)
{
	// No culling and no depth buffer when drawing skybox
	glDisable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);

	bind_shader(global_skybox_shader);

	set_shader_texture_unit(global_skybox_shader, skybox_texture_unit);

	set_shader_camera(global_skybox_shader, c);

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

void render(env e, camera c)
{
	clear_screen();
	
	// Skybox texture could have changed due to GUI
	update_skybox_texture();

	draw_skybox(c);

	draw_particles(e, c);
	draw_sources(e, c);

	draw_border(e, c);
}


void shutdown_renderer()
{
	free_geometry(particule_geo);
	free_geometry(source_geo);

	free_geometry(borders_geo);
	free_geometry(skybox_geo);

	free_batcher(particule_batcher);
	free_batcher(source_batcher);

	free_global_shaders();
	free_global_textures();
}
