#ifndef SHADER_H
#define SHADER_H

#include "glad/glad.h"
#include <stddef.h>

// Shaders compilés à l'initialisation
#define DEFAULT_SHADER_PROGRAM 0
#define TOTAL_START_SHADER_AMOUNT 1

// Disposition des attribut dan les shaders
extern const GLuint VERTEX_ATTR_POSITION;
extern const GLuint VERTEX_ATTR_COLOR;
extern const GLuint INSTANCE_ATTR_POSITION;
extern const GLuint INSTANCE_ATTR_SCALE;
extern const GLuint INSTANCE_ATTR_COLOR;

void init_shaders();

GLuint get_shader_program(unsigned int index);

GLuint create_shader(char* path, GLuint type);
GLuint create_shader_program(GLuint* shaders, unsigned int size);

#endif // SHADER_H
