#include "layer.h"
#include <stdio.h>

void layer_init(layer_t *layer, int max_vfxs)
{
	layer->max_vfxs = max_vfxs;
	layer->vfxs = malloc(sizeof(vfx_t *) * max_vfxs);
	for (int i = 0; i < max_vfxs; i++)
		layer->vfxs[i] = NULL;
	layer->x_start = 0;
	layer->y_start = 0;
}

void layer_init_offset(layer_t *layer, int max_vfxs, int x_offset, int y_offset)
{
	layer->max_vfxs = max_vfxs;
	layer->vfxs = malloc(sizeof(vfx_t *) * max_vfxs);
	for (int i = 0; i < max_vfxs; i++)
		layer->vfxs[i] = NULL;
	layer->x_start = x_offset;
	layer->y_start = y_offset;
}

void layer_free(layer_t *layer)
{
	if (layer == NULL)
		return;

	for (int i = 0; i < layer->max_vfxs; i++)
	{
		vfx_free(layer->vfxs[i]);
		layer->vfxs[i] = NULL;
	}

	free(layer->vfxs);
	free(layer);
}

void layer_draw(framebuffer_t *fb, layer_t *layer)
{
	for (int i = 0; i < layer->max_vfxs; i++)
	{
		if (layer->vfxs[i] == NULL)
			continue;

		vfx_draw_with_offset(fb, layer->vfxs[i], layer->x_start, layer->y_start);
	}
}
