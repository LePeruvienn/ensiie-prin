#ifndef WINDOW_H
#define WINDOW_H

#include <stdbool.h>

typedef struct window_s* window;

window create_window(int width, int height, const char* title);
void free_window(window w);

bool window_should_close(window w);
void window_update_events(window w);
void window_wait_events(window w, double timeout);

int window_get_width(window w);
int window_get_height(window w);
float window_get_time(window w);
void* window_get_native_handle(window w);
void window_get_framebuffer_size(window w, int* width, int* height);

#endif