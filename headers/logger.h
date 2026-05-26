#ifndef LOG_H
#define LOG_H

#ifndef LOG_ENABLED
	#define LOG_ENABLED 1
#endif

#ifndef EXIT_ON_ERROR
	#define EXIT_ON_ERROR 1
#endif

#if LOG_ENABLED

	#include <stdio.h>

	#define LOG_HEADER(fd, header, fmt, ...) fprintf(fd, "[%s]: " fmt "\n", header, ##__VA_ARGS__)
	#define LOG_HEADER_FILE(fd, header, fmt, ...) fprintf(fd, "[%s] %s:%d: " fmt "\n", header, __FILE__, __LINE__, ##__VA_ARGS__)

	#define LOG(fmt, ...) printf(fmt "\n", ##__VA_ARGS__)
	#define LOG_WARNING(fmt, ...) LOG_HEADER(stdout, "WARNING", fmt, ##__VA_ARGS__)
	#define LOG_INFO(fmt, ...) LOG_HEADER(stdout, "INFO", fmt, ##__VA_ARGS__)

	#if !EXIT_ON_ERROR
		#define LOG_ERROR(fmt, ...) LOG_HEADER_FILE(stderr, "ERROR", fmt, ##__VA_ARGS__)
	#endif

#else

	#define LOG(fmt, ...)
	#define LOG_ERROR(fmt, ...)
	#define LOG_INFO(fmt, ...)

#endif

#define EXIT_PROGRAM(code) do { LOG("Program exited with code %d", code); exit(code); } while(0)
#define EXIT_ERROR(code, fmt, ...) do { LOG_ERROR(fmt, ##__VA_ARGS__); EXIT_PROGRAM(code); } while(0)

#if LOG_ENABLED && EXIT_ON_ERROR

	#include <stdlib.h>

	#define LOG_ERROR(fmt, ...)                                    \
		do { LOG_HEADER_FILE(stderr, "ERROR", fmt, ##__VA_ARGS__); \
			 LOG_INFO("Exit on error is active exiting ...");      \
			 EXIT_PROGRAM(EXIT_FAILURE);                           \
		} while(0)
#endif

#endif // LOG_H
