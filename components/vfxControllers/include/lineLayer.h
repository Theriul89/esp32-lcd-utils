#ifndef LINE_LAYER_H
#define LINE_LAYER_H

#include "layer.h"

typedef struct
{
	layer_t *layerData;

	int screen_width;
	int screen_height;

	vfx_t highlights[4];
	int ranges[8];
	double lineFills[4];

	uint16_t edge_black[1], bg_red[1], fg_red[1], bg_blue[1], fg_blue[1], edge_white[1], edge_purple[1];
} layer_lines_t;

void layer_lines_init(layer_lines_t *layer, int width, int height);

void layer_lines_update(layer_lines_t *layer, int dfjk[4]);

#endif