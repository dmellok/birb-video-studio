/* Filming controls. Called only by the task that owns LVGL. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
enum { DIRECT_LINE = 768, DIRECT_FRAME = 480 * 800 / 4, DIRECT_POINTS = 48 };
typedef void (*direct_path_t)(const int (*)[2], int, int);
size_t px_direct_command(const char *cmd, char *out, direct_path_t path, bool busy);
void px_direct_mark(bool down, int x, int y);
void px_direct_markers(bool enabled);
bool px_direct_marking(void);
