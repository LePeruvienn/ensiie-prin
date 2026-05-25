#include "shader.h"
#include "logger.h"

#include "glad/glad.h"

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define MAX_SHADER_PROGRAM_AMOUNT 10

// Disposition des attribut dan les shaders
const GLuint VERTEX_ATTR_POSITION   = 0;
const GLuint VERTEX_ATTR_COLOR      = 1;
const GLuint INSTANCE_ATTR_POSITION = 2;
const GLuint INSTANCE_ATTR_SCALE    = 3;
const GLuint INSTANCE_ATTR_COLOR    = 4;

GLuint shader_programs[MAX_SHADER_PROGRAM_AMOUNT];
unsigned int shader_programs_size = 0;

void init_shader_programs()
{
	// Set shaders programs 0 by default
	for (int i = 0; i < MAX_SHADER_PROGRAM_AMOUNT; i++)
	{
		shader_programs[i] = 0;
	}
}

void add_shader_program(GLuint program)
{
	shader_programs[shader_programs_size] = program;
	shader_programs_size++;
}

void init_shaders()
{
	LOG_INFO("Loading shaders ...\n");

	init_shader_programs();

	GLuint vert_shader = create_shader("assets/shader/vert.glsl", GL_VERTEX_SHADER);
	GLuint frag_shader = create_shader("assets/shader/frag.glsl", GL_FRAGMENT_SHADER);

	GLuint shaders_1[] = {vert_shader, frag_shader};

	shader_programs[DEFAULT_SHADER_PROGRAM] = create_shader_program(shaders_1, 2);

	shader_programs_size = TOTAL_START_SHADER_AMOUNT;

	/*
	bool is_all_ok = true;
	for (int i = 0; i < MAX_SHADER_PROGRAM_AMOUNT; i++)
	{
		if (!shader_programs[i] && is_all_ok)
		{
			is_all_ok = false;
			LOG_ERROR("Some shader programs have not been successfully loaded.\n");
		}
	}
	
	if (is_all_ok)
	{
		LOG_INFO("Successfully loaded all shaders !");
	}
	*/
}

GLuint get_shader_program(unsigned int index)
{
	if (index >= shader_programs_size)
	{
		return 0;
	}

	return shader_programs[index];
}

int get_source_buf(char* path, char** out)
{
	int fd = open(path, O_RDONLY);

	if (fd == -1)
	{
		return 1;
	}

	size_t size = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);

	char* buf = malloc((size + 1) * sizeof(char));
	buf[size] = '\0';
	
	if (read(fd, buf, size) == -1)
	{
		return 1;
	}

	close(fd);

	*out = buf;

	return 0;
}

int get_shader_status(GLuint shader, GLenum pname)
{
	int  success;
	char infoLog[512];

	glGetShaderiv(shader, pname, &success);

	if(!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		LOG_ERROR("shader status failed, %s", infoLog);
	}

	return success;
}

int get_program_status(GLuint program, GLenum pname)
{
	int  success;
	char infoLog[512];

	glGetProgramiv(program, pname, &success);

	if(!success)
	{
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		LOG_ERROR("program status failed, %s", infoLog);
	}

	return success;
}

GLuint create_shader(char* path, GLuint type)
{
	GLuint shader = 0;
	shader = glCreateShader(type);

	char* buf;

	if (get_source_buf(path, &buf) != 0)
	{
		LOG_ERROR("Error: get_source_buf failed");
		return 1;
	}

	const char* source = buf;

	glShaderSource(shader, 1, &source, NULL);
	glCompileShader(shader);

	if (!get_shader_status(shader, GL_COMPILE_STATUS))
	{
		LOG_ERROR("GL_COMPILE_STATUS failed");
	}

	return shader;
}

GLuint create_shader_program(GLuint* shaders, unsigned int size)
{
	GLuint shader_program = 0;

	shader_program = glCreateProgram();

	for (size_t i = 0; i < size; i++)
	{
		glAttachShader(shader_program, shaders[i]);
	}

	glLinkProgram(shader_program);

	if (!get_program_status(shader_program, GL_LINK_STATUS))
	{
		LOG_ERROR("GL_LINK_STATUS failed");
	}

	return shader_program;
}

