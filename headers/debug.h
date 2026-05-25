#ifndef DEBUG_H
#define DEBUG_H

#define DEBUG_ENABLED 1

#if DEBUG_ENABLED

	#include "logger.h"
	#include "glad/glad.h"

	#define GL_CALL(func) \
		do \
		{ \
			func; \
			GLenum err;\
			while ((err = glGetError()) != GL_NO_ERROR) \
			{ \
				LOG_ERROR("OpenGL error after %x | %s", err, #func); \
			}\
		} \
		while(0)

#else

	#define GL_CALL(func) func

#endif

#endif // DEBUG_H
