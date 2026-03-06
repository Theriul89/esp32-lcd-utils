#ifndef SPARKLEVFX_H
#define SPARKLEVFX_H

#include "layer.h"

typedef struct
{
	layer_t *layerData;

	int screen_width;
	int screen_height;

} vfx_sparkle_layer_t;

void vfx_sparkle_init(vfx_sparkle_layer_t *layer, int screen_width, int screen_height);

void vfx_sparkle_update(vfx_sparkle_layer_t *layer);

#endif