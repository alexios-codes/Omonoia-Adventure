#include "ellipseobstacle.h"
#include "config.h"
#include "graphics.h"
#include <algorithm>
#include <cmath>

EllipseObstacle::EllipseObstacle(const Box& box)
	: Obstacle(box), radius_x(box.width / 2.0f), radius_y(box.height / 2.0f)
{
}

bool EllipseObstacle::blocks(float px, float py, float half_size) const
{
	// How far the square of the player is from the centre of the ellipse
	// (0 when the centre is inside the square)
	const float dx = std::max(std::fabs(px - x) - half_size, 0.0f);
	const float dy = std::max(std::fabs(py - y) - half_size, 0.0f);

	// Inside the ellipse equation: (dx/rx)^2 + (dy/ry)^2 <= 1
	const float nx = dx / radius_x;
	const float ny = dy / radius_y;
	return nx * nx + ny * ny <= 1.0f;
}

bool EllipseObstacle::contains(float px, float py, float margin) const
{
	// The ellipse made bigger by margin
	const float nx = (px - x) / (radius_x + margin);
	const float ny = (py - y) / (radius_y + margin);
	return nx * nx + ny * ny <= 1.0f;
}

void EllipseObstacle::drawGlow() const
{
	// The same layers as the rectangles, but each one is an ellipse made of short lines
	const float spread = 2.0f;   // how much the radius grows per layer (the rectangles grow 2 on each side)
	const int points = 64;
	for (int layer = 0; layer < GLOW_LAYERS; layer++)
	{
		const graphics::Brush brush = glowBrush(layer);
		const float rx = radius_x + layer * spread;
		const float ry = radius_y + layer * spread;

		float previous_x = x + rx;
		float previous_y = y;
		for (int i = 1; i <= points; i++)
		{
			const float angle = 6.2831853f * i / points;
			const float point_x = x + rx * std::cos(angle);
			const float point_y = y + ry * std::sin(angle);
			graphics::drawLine(previous_x, previous_y, point_x, point_y, brush);
			previous_x = point_x;
			previous_y = point_y;
		}
	}
}

void EllipseObstacle::drawDebugBox() const
{
	// Debug only: red outline of the ellipse itself
	graphics::Brush brush;
	brush.outline_opacity = 1.0f;
	brush.outline_width = 2.0f;
	brush.outline_color[0] = 1.0f;
	brush.outline_color[1] = 0.0f;
	brush.outline_color[2] = 0.0f;

	const int points = 64;
	float previous_x = x + radius_x;
	float previous_y = y;
	for (int i = 1; i <= points; i++)
	{
		const float angle = 6.2831853f * i / points;
		const float point_x = x + radius_x * std::cos(angle);
		const float point_y = y + radius_y * std::sin(angle);
		graphics::drawLine(previous_x, previous_y, point_x, point_y, brush);
		previous_x = point_x;
		previous_y = point_y;
	}
}

void EllipseObstacle::draw()
{
	if (DEBUG_DRAW_COLLISION_BOXES)
	{
		graphics::Brush zone;
		zone.outline_opacity = 0.6f;
		zone.outline_width = 1.0f;
		zone.outline_color[0] = 1.0f;
		zone.outline_color[1] = 1.0f;
		zone.outline_color[2] = 1.0f;

		// Outline of the area the player cannot enter: for each direction, find
		// (by halving) how far from the centre the player is still blocked
		const int points = 64;
		const float max_distance = std::max(radius_x, radius_y) + PLAYER_COLLISION_HALF_SIZE * 2.0f;
		float previous_x = 0.0f;
		float previous_y = 0.0f;
		for (int i = 0; i <= points; i++)
		{
			const float angle = 6.2831853f * i / points;
			const float dir_x = std::cos(angle);
			const float dir_y = std::sin(angle);

			float inside = 0.0f;
			float outside = max_distance;
			for (int step = 0; step < 16; step++)
			{
				const float middle = (inside + outside) / 2.0f;
				if (blocks(x + dir_x * middle, y + dir_y * middle, PLAYER_COLLISION_HALF_SIZE))
					inside = middle;
				else
					outside = middle;
			}

			const float point_x = x + dir_x * inside;
			const float point_y = y + dir_y * inside;
			if (i > 0)
				graphics::drawLine(previous_x, previous_y, point_x, point_y, zone);
			previous_x = point_x;
			previous_y = point_y;
		}
	}

	if (DEBUG_DRAW_COLLISION_BOXES)
		drawDebugBox();

	WorldObject::draw();
}