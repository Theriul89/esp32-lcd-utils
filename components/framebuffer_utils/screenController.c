#include "screenController.h"

void screenController_init(
		screenController_t *sc,
		esp_lcd_panel_handle_t *handle,
		int width,
		int height,
		int maxLayers,
		uint16_t backgroundColor)
{
	sc->fb = malloc(sizeof(framebuffer_t));
	sc->fb->width = width;
	sc->fb->height = height;
	sc->fb->data = malloc(sizeof(uint16_t) * width * height);

	sc->handle = handle;
	sc->width = width;
	sc->height = height;
	sc->max_layers = maxLayers;
	sc->layers = malloc(sizeof(layer_t *) * maxLayers);
	for (int i = 0; i < maxLayers; i++)
		sc->layers[i] = NULL;

	sc->backgroundColor = backgroundColor;
}

void screenController_draw(screenController_t *sc)
{
	int width = sc->fb->width;
	int height = sc->fb->height;

	for (int r = 0; r < height; r++)
	{
		for (int c = 0; c < width; c++)
		{
			sc->fb->data[r * width + c] = sc->backgroundColor;
		}
	}

	for (int i = 0; i < sc->max_layers; i++)
	{
		if (sc->layers[i] != NULL)
		{
			layer_draw(sc->fb, sc->layers[i]);
		}
	}

	framebuffer_draw(sc->fb, sc->handle);
}

void screenController_free(screenController_t *sc)
{
	framebuffer_free(sc->fb);
	sc->fb = NULL;

	// free(sc->handle); // ???

	for (int i = 0; i < sc->max_layers; i++)
	{
		layer_free(sc->layers[i]);
	}
	free(sc->layers);
	sc->layers = NULL;
}