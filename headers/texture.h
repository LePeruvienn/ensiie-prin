#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"

typedef struct texture* texture;

texture create_texture_skybox(const char** faces_images_paths);

void free_texture(texture t);

void bind_texture(texture t, GLuint unit);
void unbind_texture(texture t);

#endif // TEXTURE_H
