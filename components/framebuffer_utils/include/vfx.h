#ifndef VFS_H
#define VFS_H

#include <stdint.h>
#include <stddef.h>
#include "frameBuffer.h"

typedef struct
{
	int x_offset;
	int y_offset;

	int width;
	int height;

	uint16_t transparency_color;

	short alpha;
	int loopsize;
	short freeable;

	uint16_t *dataBuffer;
} vfx_t;

void vfx_init(
		vfx_t *vfx,
		int x_offset,
		int y_offset,
		int width,
		int height,
		uint16_t *dataBuffer);

void vfx_init_alpha(
		vfx_t *vfx,
		int x_offset,
		int y_offset,
		int width,
		int height,
		uint16_t *dataBuffer,
		uint16_t transparencyColor);

void vfx_setFreeability(vfx_t *vfx, short freeability);

void vfx_draw(framebuffer_t *fb, vfx_t *vfx);

void vfx_draw_with_offset(framebuffer_t *fb, vfx_t *vfx, int x_offset, int y_offset);

void vfx_free(vfx_t *vfx);

#endif