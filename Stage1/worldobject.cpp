#include "worldobject.h"
#include "config.h"
#include "graphics.h"
#include <cmath>

WorldObject::WorldObject(const Box& box)
	: x(box.x), y(box.y), width(box.width), height(box.height)
{
}

bool WorldObject::blocks(float, float, float) const
{
	return false;
}

void WorldObject::interact(Player&)
{
}

void WorldObject::init()
{
}

void WorldObject::update(float)
{
}

void WorldObject::draw()
{
	if (highlighted)
		drawGlow();
}

bool WorldObject::contains(float px, float py, float margin) const
{
	return px >= x - width / 2.0f - margin && px <= x + width / 2.0f + margin
		&& py >= y - height / 2.0f - margin && py <= y + height / 2.0f + margin;
}

bool WorldObject::updateHighlight(float player_x, float player_y)
{
	graphics::MouseState mouse;
	graphics::getMouseState(mouse);

	// The mouse position is converted from window to canvas coordinates
	const float mouse_x = graphics::windowToCanvasX(mouse.cur_pos_x);
	const float mouse_y = graphics::windowToCanvasY(mouse.cur_pos_y);

	// "Close" means: the player is within INTERACT_RANGE of the area it is not allowed to enter
	const bool player_is_close = contains(player_x, player_y, PLAYER_COLLISION_HALF_SIZE + INTERACT_RANGE);

	// "Hovering" means: the mouse is exactly over the object
	const bool mouse_is_over = contains(mouse_x, mouse_y, 0.0f);

	highlighted = player_is_close && mouse_is_over;

	return highlighted && mouse.button_left_pressed;
}

graphics::Brush WorldObject::glowBrush(int layer) const
{
	// The glow breathes slowly
	const float pulse = 0.7f + 0.3f * std::sin(graphics::getGlobalTime() / 120.0f);

	graphics::Brush glow;
	glow.fill_opacity = 0.0f;
	glow.outline_width = 3.0f;
	glow.outline_color[0] = 1.0f;
	glow.outline_color[1] = 1.0f;
	glow.outline_color[2] = 1.0f;

	const float fade = 1.0f - static_cast<float>(layer) / GLOW_LAYERS;
	glow.outline_opacity = pulse * (layer == 0 ? 1.0f : 0.5f * fade);
	return glow;
}

void WorldObject::drawGlow() const
{
	// Layer 0 is a sharp outline exactly on the edge of the object's rectangle.
	// The next layers are only a few pixels bigger and fainter, so the glow
	// stays glued to the outline instead of spreading around it.
	const float spread = 4.0f;
	for (int i = 0; i < GLOW_LAYERS; i++)
		graphics::drawRect(x, y, width + i * spread, height + i * spread, glowBrush(i));
}