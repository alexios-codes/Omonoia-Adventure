#include "obstacle.h"
#include "config.h"
#include "graphics.h"

Obstacle::Obstacle(const Box& box)
	: WorldObject(box)
{
}

bool Obstacle::blocks(float px, float py, float half_size) const
{
	// The rectangle is grown by the size of the player, so the player can be treated as a point
	return contains(px, py, half_size);
}

void Obstacle::draw()
{
	if (DEBUG_DRAW_COLLISION_BOXES)
	{
		// Thin outline of the area the player cannot enter (no colours, no fill)
		graphics::Brush zone;
		zone.fill_opacity = 0.0f;
		zone.outline_opacity = 0.6f;
		zone.outline_width = 1.0f;
		zone.outline_color[0] = 1.0f;
		zone.outline_color[1] = 1.0f;
		zone.outline_color[2] = 1.0f;
		graphics::drawRect(x, y, width + PLAYER_COLLISION_HALF_SIZE * 2.0f,
			height + PLAYER_COLLISION_HALF_SIZE * 2.0f, zone);

		drawDebugBox();
	}

	WorldObject::draw();
}

void Obstacle::drawDebugBox() const
{
	graphics::Brush box;
	box.fill_opacity = 0.0f;
	box.outline_opacity = 1.0f;
	box.outline_width = 2.0f;
	box.outline_color[0] = 1.0f;
	box.outline_color[1] = 0.0f;
	box.outline_color[2] = 0.0f;
	graphics::drawRect(x, y, width, height, box);
}
