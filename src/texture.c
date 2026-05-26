#include "texture.h"
#include "logger.h"

#include "glad/glad.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdlib.h>
#include <stdbool.h>

struct texture
{
	GLuint id;
	int width;
	int height;
};

texture create_texture_skybox(const char** faces_images_paths)
{
	texture t = malloc(sizeof(struct texture));

	// Génération de la texture OpenGL et bind
	glGenTextures(1, &t->id);
	glBindTexture(GL_TEXTURE_CUBE_MAP, t->id);
	// Paramêtre de la texture pour évitier des bugs sur les côtés
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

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

			stbi_image_free(data);
		}
		else
		{
			LOG_ERROR("Failed to load texture : %s", faces_images_paths[i]);
			stbi_image_free(data);
		}
	}

	return t;
}

void free_texture(texture t)
{
	free(t);
}



void bind_texture_skybox(texture t, GLint unit)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, t->id);
}
