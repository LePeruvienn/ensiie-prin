#include "shader.h"
#include "logger.h"
#include "camera.h"
#include "debug.h"
#include "matrix.h"

#include "glad/glad.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define CHECK_SHADER_IS_NULL(s, msg, ret) \
	do { if (s == NULL) {                 \
		LOG_ERROR(msg); return ret;       \
	}} while(0)

#define LOG_SHADER_IS_OK(s, n)                         \
	do { if (s != NULL) LOG_INFO("[%s] : OK", n);      \
	     else           LOG_ERROR("[%s] : FAILED", n); \
	} while (0)

struct shader
{
	// ID du shader OpenGL 
	GLuint program;

	// location caméra
	GLint loc_camera_position;
	GLint loc_camera_target;
	GLint loc_camera_fov;
	GLint loc_aspect_ratio;

	// locations model
	GLint loc_model_position;
	GLint loc_model_scale;
	GLint loc_model_color;

	// texture
	GLint loc_texture_cube;

	// Matrices
	GLint loc_view_matrix;
	GLint loc_proj_matrix;
	GLint loc_model_matrix;

	// Lumière
	GLint loc_ambient_strength;
	GLint loc_light_pos;
	GLint loc_light_color;
};

// Nom des variables uniformes
const char* U_NAME_CAMERA_POSITION = "uCameraPosition";
const char* U_NAME_CAMERA_TARGET   = "uCameraTarget";
const char* U_NAME_CAMERA_FOV      = "uCameraFOV";
const char* U_NAME_ASPECT_RATIO    = "uAspectRatio";

const char* U_NAME_MODEL_POSITION  = "uModelPosition";
const char* U_NAME_MODEL_SCALE     = "uModelScale";
const char* U_NAME_MODEL_COLOR     = "uModelColor";

const char* U_NAME_TEXTURE_CUBE    = "uTextureCube";

const char* U_NAME_VIEW_MATRIX     = "uView";
const char* U_NAME_PROJ_MATRIX     = "uProj";
const char* U_NAME_MODEL_MATRIX    = "uModel";

// Lumière
const char* U_NAME_AMBIENT_STRENGTH = "uAmbientStrength";
const char* U_NAME_LIGHT_POS        = "uLightPos";
const char* U_NAME_LIGHT_COLOR      = "uLightColor";

// Shaders globaux précharger à l'intialisations
shader global_default_shader = NULL;
shader global_particle_shader = NULL;
shader global_source_shader = NULL;
shader global_skybox_shader = NULL;

int get_source_buf(const char* path, char** out)
{
	FILE* file = fopen(path, "rb");

	if (file == NULL)
	{
		return 1;
	}

	if (fseek(file, 0, SEEK_END) != 0)
	{
		fclose(file);
		return 1;
	}

	long size = ftell(file);

	if (size < 0)
	{
		fclose(file);
		return 1;
	}

	rewind(file);

	char* buf = malloc((size + 1) * sizeof(char));

	if (buf == NULL)
	{
		fclose(file);
		return 1;
	}

	size_t read_size = fread(buf, 1, size, file);

	fclose(file);

	if (read_size != (size_t)size)
	{
		free(buf);
		return 1;
	}

	buf[size] = '\0';

	*out = buf;

	return 0;
}

int get_shader_status(GLuint shader, GLenum pname, const char* shader_name)
{
	int  success;
	char infoLog[512];

	glGetShaderiv(shader, pname, &success);

	if(!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);

		if (shader_name != NULL)
			LOG_ERROR("shader \"%s\" status failed :\n    %s", shader_name, infoLog);
		else
			LOG_ERROR("shader status failed :\n    %s", infoLog);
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

void create_global_shaders()
{
	LOG_INFO("Loading shaders ...\n");


	global_default_shader = create_shader(
		"assets/shader/vert/default.glsl",
		"assets/shader/frag/default.glsl"
	);

	global_particle_shader = create_shader(
		"assets/shader/vert/instancied_v2.glsl",
		"assets/shader/frag/lighting_v2.glsl"
	);

	global_source_shader = create_shader(
		"assets/shader/vert/instancied_v2.glsl",
		"assets/shader/frag/default.glsl"
	);

	global_skybox_shader = create_shader(
		"assets/shader/vert/skybox.glsl",
		"assets/shader/frag/skybox.glsl"
	);

	LOG_SHADER_IS_OK(global_default_shader, "global_default_shader");
	LOG_SHADER_IS_OK(global_particle_shader, "global_particle_shader");
	LOG_SHADER_IS_OK(global_source_shader, "global_source_shader");
	LOG_SHADER_IS_OK(global_skybox_shader, "global_skybox_shader");
}

void free_global_shaders()
{
	free_shader(global_default_shader);
	free_shader(global_particle_shader);
	free_shader(global_source_shader);
	free_shader(global_skybox_shader);

	global_default_shader = NULL;
	global_particle_shader = NULL;
	global_source_shader = NULL;
	global_skybox_shader = NULL;
}

int compile_shader(const char* path, GLuint type, GLuint* out)
{
	GLuint shader = glCreateShader(type);

	char* buf = NULL;

	if (get_source_buf(path, &buf) != 0)
	{
		LOG_ERROR("failed to read shader source.");

		if (buf != NULL)
		{
			free(buf);
		}

		return 1;
	}

	const char* source = buf;

	glShaderSource(shader, 1, &source, NULL);
	glCompileShader(shader);

	free(buf);

	if (!get_shader_status(shader, GL_COMPILE_STATUS, path))
	{
		LOG_ERROR("GL_COMPILE_STATUS failed");
		return 2;
	}

	*out = shader;

	return 0;
}

int compile_shader_program(GLuint* shaders, unsigned int size, GLuint* out)
{
	GLuint shader_program = glCreateProgram();

	for (size_t i = 0; i < size; i++)
	{
		glAttachShader(shader_program, shaders[i]);
	}

	glLinkProgram(shader_program);

	if (!get_program_status(shader_program, GL_LINK_STATUS))
	{
		LOG_ERROR("GL_LINK_STATUS failed");
		return 1;
	}

	*out = shader_program;

	return 0;
}

shader create_shader(const char* vert_shader_path, const char* frag_shader_path)
{
	shader s = malloc(sizeof(struct shader));

	GLuint vert_shader;

	if (compile_shader(vert_shader_path, GL_VERTEX_SHADER, &vert_shader) != 0)
	{
		LOG_ERROR("Failed to compile vertex shader.");
		return NULL;
	}

	GLuint frag_shader;

	if (compile_shader(frag_shader_path, GL_FRAGMENT_SHADER, &frag_shader) != 0)
	{
		LOG_ERROR("Failed to compile fragment shader.");
		return NULL;
	}

	GLuint shaders[2] = {vert_shader, frag_shader};

	if (compile_shader_program(shaders, 2, &s->program) != 0)
	{
		LOG_ERROR("Failed to compile shader program.");
		return NULL;
	}

	glDeleteShader(vert_shader);
	glDeleteShader(frag_shader);

	s->loc_camera_position = glGetUniformLocation(s->program, U_NAME_CAMERA_POSITION);
	s->loc_camera_target   = glGetUniformLocation(s->program, U_NAME_CAMERA_TARGET);
	s->loc_camera_fov      = glGetUniformLocation(s->program, U_NAME_CAMERA_FOV);
	s->loc_aspect_ratio    = glGetUniformLocation(s->program, U_NAME_ASPECT_RATIO);
	s->loc_model_position  = glGetUniformLocation(s->program, U_NAME_MODEL_POSITION);
	s->loc_model_scale     = glGetUniformLocation(s->program, U_NAME_MODEL_SCALE);
	s->loc_model_color     = glGetUniformLocation(s->program, U_NAME_MODEL_COLOR);
	s->loc_texture_cube    = glGetUniformLocation(s->program, U_NAME_TEXTURE_CUBE);

	s->loc_view_matrix     = glGetUniformLocation(s->program, U_NAME_VIEW_MATRIX);
	s->loc_proj_matrix     = glGetUniformLocation(s->program, U_NAME_PROJ_MATRIX);
	s->loc_model_matrix    = glGetUniformLocation(s->program, U_NAME_MODEL_MATRIX);

	s->loc_ambient_strength = glGetUniformLocation(s->program, U_NAME_AMBIENT_STRENGTH);
	s->loc_light_pos = glGetUniformLocation(s->program, U_NAME_LIGHT_POS);
	s->loc_light_color = glGetUniformLocation(s->program, U_NAME_LIGHT_COLOR);

	return s;
}

void free_shader(shader s)
{
	free(s);
}

void bind_shader(shader s)
{
	if (s == NULL)
	{
		LOG_ERROR("Tried to bind a NULL shader.");
		return;
	}

	glUseProgram(s->program);
}

void unbind_shader()
{
	glUseProgram(0);
}

void set_shader_camera(shader s, camera c)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set camera uniform to a NULL shader.", );

	vec pos    = camera_get_position(c);
	vec target = camera_get_target(c);

	float fov  = camera_get_fov(c);
	float aspect = camera_get_aspect(c);

	static bool print_warnining_not_used = true;

	bool is_loc_camera_pos_used    = s->loc_camera_position != -1;
	bool is_loc_camera_target_used = s->loc_camera_target   != -1;
	bool is_loc_camera_fov_used    = s->loc_camera_fov      != -1;
	bool is_loc_aspect_ratio_used  = s->loc_aspect_ratio    != -1;
	bool is_loc_view_matrix_used   = s->loc_view_matrix     != -1;
	bool is_loc_proj_matrix_used   = s->loc_proj_matrix     != -1;

	if (print_warnining_not_used  && (!is_loc_camera_pos_used    ||
	                                  !is_loc_camera_target_used || 
	                                  !is_loc_camera_fov_used    ||
	                                  !is_loc_aspect_ratio_used  ||
	                                  !is_loc_view_matrix_used   ||
	                                  !is_loc_proj_matrix_used   ))
	{
		LOG_WARNING("Some camera uniform location are not used (-1).");
		print_warnining_not_used = false;
	}

	if (is_loc_camera_pos_used)
	GL_CALL(glUniform3f(s->loc_camera_position,
	                    vec_get_x(pos),
	                    vec_get_y(pos),
	                    vec_get_z(pos)));

	if (is_loc_camera_target_used)
	GL_CALL(glUniform3f(s->loc_camera_target,
	                    vec_get_x(target),
	                    vec_get_y(target),
	                    vec_get_z(target)));

	if (is_loc_camera_fov_used)
	GL_CALL(glUniform1f(s->loc_camera_fov, fov));

	if(is_loc_aspect_ratio_used)
	GL_CALL(glUniform1f(s->loc_aspect_ratio, aspect));

	if(is_loc_view_matrix_used)
	{
		mat4 view = get_camera_view(c);
		float* view_data = mat4_get_data(view);

		// LOG_INFO("View matrix data");
		// mat4_print(view);

		GL_CALL(glUniformMatrix4fv(s->loc_view_matrix, 1, GL_FALSE, view_data));

		free_mat4(view);
	}

	if (is_loc_proj_matrix_used)
	{
		mat4 proj = get_camera_projection(c);
		float* proj_data = mat4_get_data(proj);

		// LOG_INFO("Projection matrix data");
		// mat4_print(proj);

		GL_CALL(glUniformMatrix4fv(s->loc_proj_matrix, 1, GL_FALSE, proj_data));
	
		free_mat4(proj);
	}
}

void set_shader_model(shader s,
                      float x, float y, float z,
                      float sx, float sy, float sz)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set camera uniform to a NULL shader.", );

	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && s->loc_model_matrix == -1)
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
		return;
	}

	mat4 model = create_mat4(
		sx,  0.f, 0.f, 0.f,
		0.f,  sy, 0.f, 0.f,
		0.f, 0.f,  sz, 0.f,
		x,     y,   z, 1.f
	);

	float* model_data = mat4_get_data(model);

	LOG_INFO("Model matrix data");
	mat4_print(model);

	GL_CALL(glUniformMatrix4fv(s->loc_model_matrix, 1, GL_FALSE, model_data));
	
	free_mat4(model);
}

void set_shader_model_pos(shader s, float x, float y, float z)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set model position uniform to a NULL shader.", );
	
	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && s->loc_model_position == -1)
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
		return;
	}

	GL_CALL(glUniform3f(s->loc_model_position, x, y, z));
}

void set_shader_model_scale(shader s, float sx, float sy, float sz)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set model scale uniform to a NULL shader.", );

	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && s->loc_model_scale == -1)
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
		return;
	}

	GL_CALL(glUniform3f(s->loc_model_scale, sx, sy, sz));
}

void set_shader_texture_unit(shader s, GLint unit)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set texture cube uniform to a NULL shader.", );

	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && s->loc_texture_cube == -1)
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
		return;
	}

	GL_CALL(glUniform1i(s->loc_texture_cube, unit));
}

void set_shader_model_color(shader s, unsigned char r,
                                      unsigned char g,
                                      unsigned char b)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set model color uniform to a NULL shader.", );

	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && s->loc_model_color == -1)
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
		return;
	}

	float rf = (float) r / 255.f;
	float gf = (float) g / 255.f;
	float bf = (float) b / 255.f;

	GL_CALL(glUniform3f(s->loc_model_color, rf, gf, bf));
}

void set_shader_lighting(shader s, float strength, float* pos, float* color)
{
	CHECK_SHADER_IS_NULL(s, "Tried to set lighting uniforms to a NULL shader.", );

	float x = pos[0];
	float y = pos[1];
	float z = pos[2];

	float r = color[0];
	float g = color[1];
	float b = color[2];

	bool is_loc_ambient_strength_used = s->loc_ambient_strength != -1;
	bool is_loc_light_pos_used = s->loc_light_pos != -1;
	bool is_loc_light_color_used = s->loc_light_color != -1;

	static bool print_warnining_not_used = true;
	if (print_warnining_not_used  && (!is_loc_ambient_strength_used ||
	                                  !is_loc_light_pos_used        ||
	                                  !is_loc_light_color_used      ))
	{
		LOG_WARNING("Uniform is not used in current shader (-1).");
		print_warnining_not_used = false;
	}

	if(is_loc_ambient_strength_used)
		GL_CALL(glUniform1f(s->loc_ambient_strength, strength));

	if(is_loc_light_pos_used)
		GL_CALL(glUniform3f(s->loc_light_pos, x, y, z));


	if(is_loc_light_color_used)
		GL_CALL(glUniform3f(s->loc_light_color, r, g, b));
}
