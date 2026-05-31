#ifndef SHADER_H
#define SHADER_H

#include "camera.h"
#include "texture.h"

#include "glad/glad.h"
#include <stddef.h>

// Shaders compilés à l'initialisation
#define DEFAULT_SHADER_PROGRAM 0
#define TOTAL_START_SHADER_AMOUNT 1

typedef struct shader* shader;

typedef enum 
{
	U_CAMERA_POSITION,
	U_CAMERA_TARGET,
	U_CAMERA_FOV,
	U_ASPECT_RATIO,
	U_MODEL_POSITION,
	U_MODEL_SCALE,
	U_MODEL_COLOR,

	U_VIEW_MATRIX,
	U_PROJ_MATRIX,
	U_MODEL_MATRIX

} shader_uniform;

// Shaders crées à l'initialisation
extern shader global_default_shader;
extern shader global_particle_shader;
extern shader global_source_shader;
extern shader global_skybox_shader;

void init_shaders();

int compile_shader(const char* path, GLuint type, GLuint* out);
int compile_shader_program(GLuint* shaders, unsigned int size, GLuint* out);

shader create_shader(const char* vert_shader_path, const char* frag_shader_path);

void free_shader(shader s);

void bind_shader(shader s);
void unbind_shader();

void set_shader_camera(shader s, camera c);

void set_shader_model(shader s,
                      float x, float y, float z,
                      float sx, float sy, float sz);

void set_shader_model_pos(shader s, float x, float y, float z);
void set_shader_model_scale(shader s, float sx, float sy, float sz);

void set_shader_model_color(shader s, unsigned char r,
                                      unsigned char g,
                                      unsigned char b);

void set_shader_texture_unit(shader s, GLint unit);

void set_shader_lighting(shader s, float strength, float* pos, float* color);

#endif // SHADER_H
