#ifndef SCREEN_CONTROLLER_H
#define SCREEN_CONTROLLER_H

#include "framebuffer.h"
#include "layer.h"

typedef struct
{
	esp_lcd_panel_handle_t *handle;
	framebuffer_t *fb;
	int width;
	int height;

	layer_t **layers;
	int max_layers;

	uint16_t backgroundColor;
} screenController_t;

void screenController_init(screenController_t *sc, esp_lcd_panel_handle_t *handle, int width, int height, int maxLayers, uint16_t backgroundColor);

void screenController_draw(screenController_t *sc);

void screenController_free(screenController_t *sc);

#endif