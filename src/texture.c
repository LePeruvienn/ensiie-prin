#include "texture.h"
#include "logger.h"

#include "glad/glad.h"

// L'import de stb_image.h fait crash le linter,
// - Pas un soucis pour le programme juste pour l'IDE.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdlib.h>
#include <stdbool.h>

struct texture
{
	GLuint id;
	GLuint type;

	int width;
	int height;
};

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
