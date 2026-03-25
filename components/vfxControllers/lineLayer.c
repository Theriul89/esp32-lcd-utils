#include "lineLayer.h"

void layer_lines_init(layer_lines_t *layer, int width, int height)
{
	// #region primitive data
	for (int i = 0; i < 4; i++)
	{
		layer->lineFills[i] = 0;
		layer->ranges[2 * i] = (width / 4 * i) + 1;
		layer->ranges[2 * i + 1] = (width / 4 * (i + 1)) - 2;
	}
	layer->screen_width = width;
	layer->screen_height = height;

	uint16_t aux[7] = {
			0x00a4, 0x01ec,					 // blue bg-fg
			0x2803, 0x6007,					 // red  bg-fg
			0x0000, 0xFFFF, 0x41af}; // black white purple

	framebuffer_reverseEndian(aux, 7);

	layer->bg_blue[0] = aux[0];
	layer->fg_blue[0] = aux[1];
	layer->bg_red[0] = aux[2];
	layer->fg_red[0] = aux[3];
	layer->edge_black[0] = aux[4];
	layer->edge_white[0] = aux[5];
	layer->edge_purple[0] = aux[6];
	// #endregion

	layer_t *layerData = malloc(sizeof(layer_t));
	layer->layerData = layerData;

	// Top, bottom, 5 edges, 4 lines, 4 highlights
	layer_init(layer->layerData, 2 + 5 + 4 + 4);

	vfx_t *currentVFX;

	// #region edges
	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(currentVFX, 0, 0, layer->screen_width, 1, layer->edge_black); // Top bar
	layerData->vfxs[0] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(currentVFX, 0, layer->screen_height - 1, layer->screen_width, 1, layer->edge_white); // Bottom bar
	layerData->vfxs[1] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(currentVFX, 0, 1, 1, layer->screen_height - 1, layer->edge_black); // Left black
	layerData->vfxs[2] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(currentVFX, layer->screen_width - 1, 1, 1, layer->screen_height - 1, layer->edge_black); // Right black
	layerData->vfxs[3] = currentVFX;

	// 31-32
	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 - 1, 1,
			2, layer->screen_height - 2, layer->fg_blue); // Blue edge left
	layerData->vfxs[4] = currentVFX;
	// 63-64
	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 * 2 - 1, 1,
			2, layer->screen_height - 2, layer->edge_purple); // Purple center
	layerData->vfxs[5] = currentVFX;
	// 95-96
	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 * 3 - 1, 1,
			2, layer->screen_height - 2, layer->fg_red); // Red edge right
	layerData->vfxs[6] = currentVFX;
	// #endregion

	// #region lines
	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->bg_blue); // Blue line left
	layerData->vfxs[7] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->bg_blue); // Blue line right
	layerData->vfxs[8] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 * 2 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->bg_red); // Red line left
	layerData->vfxs[9] = currentVFX;

	currentVFX = malloc(sizeof(vfx_t));
	vfx_init(
			currentVFX, layer->screen_width / 4 * 3 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->bg_red); // Red line right
	layerData->vfxs[10] = currentVFX;
	// #endregion

	// #region highlights
	currentVFX = &layer->highlights[0];
	vfx_init(
			currentVFX, 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->fg_blue); // Blue line left
	layerData->vfxs[11] = currentVFX;

	currentVFX = &layer->highlights[1];
	vfx_init(
			currentVFX, layer->screen_width / 4 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->fg_blue); // Blue line right
	layerData->vfxs[12] = currentVFX;

	currentVFX = &layer->highlights[2];
	vfx_init(
			currentVFX, layer->screen_width / 4 * 2 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->fg_red); // Red line left
	layerData->vfxs[13] = currentVFX;

	currentVFX = &layer->highlights[3];
	vfx_init(
			currentVFX, layer->screen_width / 4 * 3 + 1, 1,
			layer->screen_width / 4 - 2, layer->screen_height - 2, layer->fg_red); // Red line right
	layerData->vfxs[14] = currentVFX;

	// #endregion

	for (int i = 0; i < 15; i++)
	{
		layerData->vfxs[i]->loopsize = 1;
	}
}

void layer_lines_update(layer_lines_t *layer, int dfjk[4])
{
	for (int i = 0; i < 4; i++)
	{
		layer->lineFills[i] = layer->lineFills[i] - (1 / 0.5 * 24); // 1 / time * FPS
		if (layer->lineFills[i] < 0)
		{
			layer->lineFills[i] = 0;
		}
		if (dfjk[i] > 0)
		{
			layer->lineFills[i] = 100;
		}

		for (int i = 0; i < 4; i++)
		{
			vfx_t *vfx = &layer->highlights[i];
			int range = (layer->ranges[2 * i + 1] - layer->ranges[2 * i]);
			vfx->width = (int)(layer->lineFills[i] * range / 100);
			vfx->x_offset = layer->ranges[2 * i] + (range / 2) - (vfx->width / 2);
		}
		// xd
	}
}