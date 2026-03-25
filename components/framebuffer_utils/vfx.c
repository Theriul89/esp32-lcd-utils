#include "vfx.h"
#include <stdio.h>

void vfx_init(vfx_t *vfx, int x_offset, int y_offset, int width, int height, uint16_t *buffer)
{
	vfx->dataBuffer = buffer;
	vfx->x_offset = x_offset;
	vfx->y_offset = y_offset;
	vfx->width = width;
	vfx->height = height;
	vfx->loopsize = width * height;
	vfx->alpha = false;
	vfx->transparency_color = 0x0000;
	vfx->freeable = false;
}

void vfx_init_alpha(vfx_t *vfx, int x_offset, int y_offset, int width, int height, uint16_t *buffer, uint16_t transparency_color)
{
	vfx->dataBuffer = buffer;
	vfx->x_offset = x_offset;
	vfx->y_offset = y_offset;
	vfx->width = width;
	vfx->height = height;
	vfx->loopsize = width * height;
	vfx->alpha = true;
	vfx->transparency_color = transparency_color;
	vfx->freeable = false;
}

void vfx_setFreeability(vfx_t *vfx, short freeability)
{
	vfx->freeable = freeability;
}

void vfx_free(vfx_t *vfx)
{
	if (vfx == NULL)
		return;

	if (vfx->freeable)
	{
		free(vfx->dataBuffer);
		free(vfx);
	}
}

void vfx_draw(framebuffer_t *fb, vfx_t *vfx)
{
	vfx_draw_with_offset(fb, vfx, 0, 0);
}

void vfx_draw_with_offset(framebuffer_t *fb, vfx_t *vfx, int x_offset, int y_offset)
{
	if (vfx->alpha == 1)
	{
		framebuffer_setRect_alpha(
				fb,
				vfx->x_offset + x_offset,
				vfx->y_offset + y_offset,
				vfx->x_offset + vfx->width + x_offset,
				vfx->y_offset + vfx->height + y_offset,
				vfx->loopsize,
				vfx->dataBuffer,
				vfx->transparency_color);
	}
	else
	{
		framebuffer_setRect(
				fb,
				vfx->x_offset + x_offset,
				vfx->y_offset + y_offset,
				vfx->x_offset + vfx->width + x_offset,
				vfx->y_offset + vfx->height + y_offset,
				vfx->loopsize,
				vfx->dataBuffer);
	}
}
