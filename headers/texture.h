#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"

typedef struct texture* texture;

// Shaders crées à l'initialisation
extern texture global_skybox_skyvoid_texture;
extern texture global_skybox_powerlines_texture;
extern texture global_skybox_sanfransisco_texture;
extern texture global_skybox_yokohama_texture;

void create_global_textures();

texture create_texture_skybox(const char** faces_images_paths);

void free_texture(texture t);

void bind_texture(texture t, GLuint unit);
void unbind_texture(texture t);

void free_global_textures();

texture get_global_texture_from_gui();

#endif // TEXTURE_H
