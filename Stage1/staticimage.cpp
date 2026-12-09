#include "staticimage.h"
#include "config.h"

StaticImage::StaticImage(const std::string& texture_file, float center_x, float center_y,
	float width, float height, bool outline)
	: x(center_x), y(center_y), width(width), height(height)
{
	brush.texture = assetPath(texture_file);
	if (!outline)
		brush.outline_opacity = 0.0f;
}

void StaticImage::init()
{
}

void StaticImage::update(float dt)
{
	// A static image never changes
}

void StaticImage::draw()
{
	graphics::drawRect(x, y, width, height, brush);
}
