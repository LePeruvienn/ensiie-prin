#ifndef SHADER_H
#define SHADER_H

#include "camera.h"
#include "texture.h"

#include "glad/glad.h"
#include <stddef.h>

// Shaders compilés à l'initialisation
#define DEFAULT_SHADER_PROGRAM 0
#define TOTAL_START_SHADER_AMOUNT 1

// Disposition des attribut dans les shaders
#define VERTEX_ATTR_POSITION   0
#define VERTEX_ATTR_COLOR      1
#define INSTANCE_ATTR_POSITION 2
#define INSTANCE_ATTR_SCALE    3
#define INSTANCE_ATTR_COLOR    4

typedef struct shader* shader;

typedef enum 
{
	U_CAMERA_POSITION,
	U_CAMERA_TARGET,
	U_CAMERA_FOV,
	U_ASPECT_RATIO,
	U_MODEL_POSITION,
	U_MODEL_SCALE,
	U_MODEL_COLOR

} shader_uniform;

// Shaders crées à l'initialisation
extern shader global_default_shader;
extern shader global_instancied_shader;
extern shader global_skybox_shader;

void init_shaders();

int compile_shader(const char* path, GLuint type, GLuint* out);
int compile_shader_program(GLuint* shaders, unsigned int size, GLuint* out);

shader create_shader(const char* vert_shader_path, const char* frag_shader_path);

void free_shader(shader s);

void bind_shader(shader s);
void unbind_shader();

void set_shader_camera(shader s, camera c);
void set_shader_aspect_ratio(shader s, float aspect_ratio);

void set_shader_model_pos(shader s, float x, float y, float z);
void set_shader_model_scale(shader s, float sx, float sy, float sz);

void set_shader_texture_unit(shader s, GLint unit);

#endif // SHADER_H
