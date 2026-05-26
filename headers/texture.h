#ifndef TEXTURE_H
#define TEXTURE_H

typedef struct texture* texture;

texture create_texture();

texture create_texture_skybox(const char* )

void free_texture(texture t);

void bind_texture();

#endif // TEXTURE_H
