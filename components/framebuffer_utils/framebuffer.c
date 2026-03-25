#include "framebuffer.h"
#include <stdlib.h>

#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"

#include "esp_err.h"
#include "esp_log.h"

int framebuffer_init(
		framebuffer_t *fb,
		int width,
		int height)
{

	if (!fb || width == 0 || height == 0)
		return -1;

	fb->width = width;
	fb->height = height;

	fb->data = malloc(width * height * sizeof(uint16_t));
	if (!fb->data)
		return -1;

	return 0;
}

void framebuffer_free(framebuffer_t *fb)
{
	if (!fb || !fb->data)
		return;

	free(fb->data);
	fb->data = NULL;
}

void framebuffer_setRect(
		framebuffer_t *fb,
		int x_start,
		int y_start,
		int x_end,
		int y_end,
		int loopsize,
		uint16_t *buffer)
{
	int width = x_end - x_start;
	// int height = y_end - y_start;

	for (int y = y_start; y < y_end; y++)
	{
		for (int x = x_start; x < x_end; x++)
		{
			if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
				continue;

			int arrOffset = (y - y_start) * width + (x - x_start);

			fb->data[y * fb->width + x] = buffer[arrOffset % loopsize];
		}
	}
}

void framebuffer_setRect_alpha(
		framebuffer_t *fb,
		int x_start,
		int y_start,
		int x_end,
		int y_end,
		int loopsize,
		uint16_t *buffer,
		uint16_t transparent_color)
{
	int width = x_end - x_start;
	// int height = y_end - y_start;

	for (int y = y_start; y < y_end; y++)
	{
		for (int x = x_start; x < x_end; x++)
		{

			if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
				continue;

			int arrOffset = (y - y_start) * width + (x - x_start);

			if (buffer[arrOffset] == transparent_color)
				continue;

			fb->data[y * fb->width + x] = buffer[arrOffset % loopsize];
		}
	}
}

void framebuffer_draw(framebuffer_t *buffer, esp_lcd_panel_handle_t *handle)
{
	ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(
			*handle,
			0, 0,													 // x_start, y_start
			buffer->width, buffer->height, // x_end, y_end
			buffer->data));
}

void framebuffer_reverseEndian(uint16_t *arr, int arrSize)
{
	for (int i = 0; i < arrSize; i++)
	{
		arr[i] = arr[i] << 8 | arr[i] >> 8;
	}
}