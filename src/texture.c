#include "texture.h"
#include "logger.h"
#include "gui.h"
#include "asset.h"
#include "interface.h"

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
	const char* black_skybox_names[6] = {
		"black_pixel_texture",
		"black_pixel_texture",
		"black_pixel_texture",
		"black_pixel_texture",
		"black_pixel_texture",
		"black_pixel_texture"
	};

	const char* skyvoid_asset_names[6] = {
		"skybox_skyvoid_right",
		"skybox_skyvoid_left",
		"skybox_skyvoid_top",
		"skybox_skyvoid_bottom",
		"skybox_skyvoid_front",
		"skybox_skyvoid_back"
	};

	const char* yokohama_asset_names[6] = {
		"skybox_yokohama_posx",
		"skybox_yokohama_negx",
		"skybox_yokohama_posy",
		"skybox_yokohama_negy",
		"skybox_yokohama_posz",
		"skybox_yokohama_negz"
	};

	const char* sanfransisco_asset_names[6] = {
		"skybox_sanfransisco_posx",
		"skybox_sanfransisco_negx",
		"skybox_sanfransisco_posy",
		"skybox_sanfransisco_negy",
		"skybox_sanfransisco_posz",
		"skybox_sanfransisco_negz"
	};

	const char* powerlines_asset_names[6] = {
		"skybox_powerlines_posx",
		"skybox_powerlines_negx",
		"skybox_powerlines_posy",
		"skybox_powerlines_negy",
		"skybox_powerlines_posz",
		"skybox_powerlines_negz"
	};

	
	// Variable d'environnement pour rendre le démarrage de l'application rapide,
	// Notamment pendant les tests perfo/leak avec valgrind
	if (get_env_bool("enable_black_skyboxes"))
	{
		global_skybox_skyvoid_texture = create_texture_skybox(black_skybox_names);
		global_skybox_powerlines_texture = create_texture_skybox(black_skybox_names);
		global_skybox_sanfransisco_texture = create_texture_skybox(black_skybox_names);
		global_skybox_yokohama_texture = create_texture_skybox(black_skybox_names);
	}
	else
	{
		global_skybox_skyvoid_texture = create_texture_skybox(skyvoid_asset_names);
		global_skybox_powerlines_texture = create_texture_skybox(powerlines_asset_names);
		global_skybox_sanfransisco_texture = create_texture_skybox(sanfransisco_asset_names);
		global_skybox_yokohama_texture = create_texture_skybox(yokohama_asset_names);
	}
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
	LOG_INFO("Loading skybox texture START");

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

		asset skybox_asset = load_asset(faces_images_paths[i]);

		if (skybox_asset == NULL)
		{
			glBindTexture(t->type, 0);
			glDeleteTextures(1, &t->id);
			free(t);

			LOG_ERROR("Failed to load skybox asset.");
			return NULL;
		}

		unsigned char* data = stbi_load_from_memory(skybox_asset->data, skybox_asset->size, &width, &height, &nrChannels, 0);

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
	if (t == NULL)
	{
		LOG_ERROR("Tried to free a NULL texture");
		return;
	}

	glDeleteTextures(1, &t->id);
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
