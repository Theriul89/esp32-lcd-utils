#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>
#include <stddef.h>

#include "esp_lcd_panel_io.h"

typedef struct
{
	uint16_t *data;
	int width;
	int height;
} framebuffer_t;

int framebuffer_init(
		framebuffer_t *fb,
		int width,
		int height);

int framebuffer_init_alpha(
		framebuffer_t *fb,
		int width,
		int height,
		uint16_t transparent_color);

void framebuffer_free(framebuffer_t *fb);

void framebuffer_setRect(
		framebuffer_t *fb,
		int x_start,
		int y_start,
		int x_end,
		int y_end,
		int loopsize,
		uint16_t *buffer);

void framebuffer_setRect_alpha(
		framebuffer_t *fb,
		int x_start,
		int y_start,
		int x_end,
		int y_end,
		int loopsize,
		uint16_t *buffer,
		uint16_t transparent_color);

void framebuffer_draw(framebuffer_t *buffer, esp_lcd_panel_handle_t *handle);

void framebuffer_reverseEndian(uint16_t *arr, int arrSize);

#endif
