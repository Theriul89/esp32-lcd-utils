#include "sparkleVFX.h"

#include "vfx.h"

const uint16_t spark_A[] = {
		0x0000, 0xFFFF, 0x0000,
		0xFFFF, 0xFFFF, 0xFFFF,
		0x0000, 0xFFFF, 0x0000};

const uint16_t spark_B[] = {
		0xFFFF, 0x0000, 0xFFFF,
		0x0000, 0xFFFF, 0x0000,
		0xFFFF, 0x0000, 0xFFFF};

const short wavePattern[] =
		{0, 2, 4, 5, 4, 2, 0, -2, -4, -5, -4, -2};

int random_int(int min, int max)
{
	return rand() % (max - min) + min;
}

static short waveStep = 0;
static short wavePhase = 0;

void vfx_sparkle_init(vfx_sparkle_layer_t *layer, int screen_width, int screen_height)
{
	layer->layerData = malloc(sizeof(layer_t));
	layer_init(layer->layerData, 20);
	vfx_t *vfxs = malloc(sizeof(vfx_t) * 20);

	layer->screen_height = screen_height;
	layer->screen_width = screen_width;
	wavePhase = random_int(0, 11);

	for (int i = 0; i < 20; i++)
	{
		int x0 = random_int(0, screen_width);
		int y0 = random_int(0, screen_height * 2);

		if (i % 2 == 0)
		{
			vfx_init_alpha(&vfxs[i], x0, y0, 3, 3, spark_A, 0x0000);
		}
		else
		{
			vfx_init_alpha(&vfxs[i], x0, y0, 3, 3, spark_B, 0x0000);
		}
		layer->layerData->vfxs[i] = &vfxs[i];
	}
}

void vfx_sparkle_update(vfx_sparkle_layer_t *layer)
{
	waveStep = wavePhase;
	for (int i = 0; i < 20; i++)
	{
		vfx_t *star = layer->layerData->vfxs[i];
		star->y_offset = star->y_offset - 1;
		star->x_offset = star->x_offset + wavePattern[waveStep];

		if (star->y_offset <= -star->height)
		{
			star->y_offset = random_int(layer->screen_height, layer->screen_height * 1.5);
		}

		waveStep = (waveStep + 1) % 12;
	}

	wavePhase = (wavePhase + 1) % 12;
}