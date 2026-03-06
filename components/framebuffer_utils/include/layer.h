#ifndef LAYER_H
#define LAYER_H

#include <stdint.h>
#include <stddef.h>
#include "frameBuffer.h"
#include "vfx.h"

typedef struct
{
	int x_start;
	int y_start;

	vfx_t **vfxs;
	int max_vfxs;
} layer_t;

void layer_init(layer_t *layer, int max_vfxs);

void layer_init_offset(layer_t *layer, int max_vfxs, int x_offset, int y_offset);

void layer_free(layer_t *layer);

void layer_draw(framebuffer_t *fb, layer_t *layer);

#endif
