#include "texture.h"
#include "logger.h"
#include "gui.h"

#include "glad/glad.h"

// L'import de stb_image.h fait crash le linter,
// - Pas un soucis pour le programme juste pour l'IDE.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdlib.h>
#include <stdbool.h>

#define LOG_TEXTURE_IS_OK(s, n)                        \
	do { if (s != NULL) LOG_INFO("[%s] : OK", n);      \
	     else           LOG_ERROR("[%s] : FAILED", n); \
	} while (0)

struct texture
{
	GLuint id;
	GLuint type;

	int width;
	int height;
};

// Shaders crées à l'initialisation
texture global_skybox_skyvoid_texture = NULL;
texture global_skybox_powerlines_texture = NULL;
texture global_skybox_sanfransisco_texture = NULL;
texture global_skybox_yokohama_texture = NULL;

void create_global_textures()
{
	const char* skyvoid_images[6] = {
		"assets/image/skybox/skyvoid/right.jpg",
		"assets/image/skybox/skyvoid/left.jpg",
		"assets/image/skybox/skyvoid/top.jpg",
		"assets/image/skybox/skyvoid/bottom.jpg",
		"assets/image/skybox/skyvoid/front.jpg",
		"assets/image/skybox/skyvoid/back.jpg"
	};

	const char* yokohama_images[6] = {
		"assets/image/skybox/yokohama/posx.jpg",
		"assets/image/skybox/yokohama/negx.jpg",
		"assets/image/skybox/yokohama/posy.jpg",
		"assets/image/skybox/yokohama/negy.jpg",
		"assets/image/skybox/yokohama/posz.jpg",
		"assets/image/skybox/yokohama/negz.jpg"
	};

	const char* sanfransisco_images[6] = {
		"assets/image/skybox/sanfransisco/posx.jpg",
		"assets/image/skybox/sanfransisco/negx.jpg",
		"assets/image/skybox/sanfransisco/posy.jpg",
		"assets/image/skybox/sanfransisco/negy.jpg",
		"assets/image/skybox/sanfransisco/posz.jpg",
		"assets/image/skybox/sanfransisco/negz.jpg"
	};

	const char* powerlines_images[6] = {
		"assets/image/skybox/powerlines/posx.jpg",
		"assets/image/skybox/powerlines/negx.jpg",
		"assets/image/skybox/powerlines/posy.jpg",
		"assets/image/skybox/powerlines/negy.jpg",
		"assets/image/skybox/powerlines/posz.jpg",
		"assets/image/skybox/powerlines/negz.jpg"
	};

	global_skybox_skyvoid_texture = create_texture_skybox(skyvoid_images);
	global_skybox_powerlines_texture = create_texture_skybox(powerlines_images);
	global_skybox_sanfransisco_texture = create_texture_skybox(sanfransisco_images);
	global_skybox_yokohama_texture = create_texture_skybox(yokohama_images);
}

void free_global_textures()
{
	free_texture(global_skybox_skyvoid_texture);
	free_texture(global_skybox_powerlines_texture);
	free_texture(global_skybox_sanfransisco_texture);
	free_texture(global_skybox_yokohama_texture);

	global_skybox_skyvoid_texture = NULL;
	global_skybox_powerlines_texture = NULL;
	global_skybox_sanfransisco_texture = NULL;
	global_skybox_yokohama_texture = NULL;
}

texture create_texture_skybox(const char** faces_images_paths)
{
	LOG_INFO("Loading skybox texture ...");

	texture t = malloc(sizeof(struct texture));
	
	t->type = GL_TEXTURE_CUBE_MAP;

	// Génération de la texture OpenGL et bind
	glGenTextures(1, &t->id);
	glBindTexture(t->type, t->id);
	// Paramêtre de la texture pour évitier des bugs sur les côtés
	glTexParameteri(t->type, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(t->type, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(t->type, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(t->type, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(t->type, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	// On lit toutes les images
	for (unsigned int i = 0; i < 6; i++)
	{
		int width;
		int height;
		int nrChannels;

		unsigned char* data = stbi_load(faces_images_paths[i], &width, &height, &nrChannels, 0);

		if (data)
		{
			stbi_set_flip_vertically_on_load(false);
			glTexImage2D
			(
				GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
				0,
				GL_RGB,
				width,
				height,
				0,
				GL_RGB,
				GL_UNSIGNED_BYTE,
				data
			);

			LOG_INFO("-> Loaded image : %s OK", faces_images_paths[i]);

			stbi_image_free(data);
		}
		else
		{
			LOG_ERROR("Failed to load texture : %s", faces_images_paths[i]);
			stbi_image_free(data);
		}
	}

	glBindTexture(t->type, 0);

	LOG_INFO("Loading skybox texture DONE !");

	return t;
}

void free_texture(texture t)
{
	free(t);
}

void bind_texture(texture t, GLuint unit)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(t->type, t->id);
}

void unbind_texture(texture t)
{
	glBindTexture(t->type, 0);
}

texture get_global_texture_from_gui()
{
	unsigned int skybox_id = g_gui_config.skybox_id;
	texture skybox_texture = NULL;

	switch(skybox_id)
	{
		case SKYBOX_SKYVOID:
			skybox_texture = global_skybox_skyvoid_texture;
			break;

		case SKYBOX_YOKOHAMA:
			skybox_texture = global_skybox_yokohama_texture;
			break;

		case SKYBOX_SANFRANSISCO:
			skybox_texture = global_skybox_sanfransisco_texture;
			break;

		case SKYBOX_POWERLINES:
			skybox_texture = global_skybox_powerlines_texture;
			break;
	}

	if (skybox_texture == NULL)
	{
		LOG_ERROR("Failed find global texture from gui skybox id : %d", skybox_id);
	}

	return skybox_texture;
}
