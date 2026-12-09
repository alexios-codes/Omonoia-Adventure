#pragma once
#include "config.h"

// A rectangle in canvas units, described by its centre and its size
struct Box
{
	float x;
	float y;
	float width;
	float height;
};

// Converts a rectangle measured on a background picture (pixels of the 1280x720 image:
// left, top, right, bottom edge) into a Box of the canvas
inline Box boxFromImage(float left, float top, float right, float bottom)
{
	return {
		imageToCanvasX((left + right) / 2.0f),
		imageToCanvasY((top + bottom) / 2.0f),
		imageToCanvasX(right - left),
		imageToCanvasY(bottom - top)
	};
}
