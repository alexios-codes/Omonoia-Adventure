#include "metroentrance.h"
#include "config.h"
#include "graphics.h"
#include <cmath>

MetroEntrance::MetroEntrance(float x, float y, float width, float height,
	float color_r, float color_g, float color_b,
	std::function<void()> on_enter)
	: Obstacle(x, y, width, height, color_r, color_g, color_b),
	on_enter(std::move(on_enter))
{
}

void MetroEntrance::interact(float player_x, float player_y)
{
	graphics::MouseState mouse;
	graphics::getMouseState(mouse);

	// The mouse position is converted from window to canvas coordinates
	const float mouse_x = graphics::windowToCanvasX(mouse.cur_pos_x);
	const float mouse_y = graphics::windowToCanvasY(mouse.cur_pos_y);

	// "Close" means: the player is within INTERACT_RANGE of the area it is not allowed to enter.
	// blocks() is reused for both checks, with a different size around the point.
	const bool player_is_close = blocks(player_x, player_y, PLAYER_HALF_SIZE + INTERACT_RANGE);

	// "Hovering" means: the mouse is exactly over the entrance
	const bool mouse_is_over = blocks(mouse_x, mouse_y, 0.0f);

	highlighted = player_is_close && mouse_is_over;

	if (highlighted && mouse.button_left_pressed && on_enter)
		on_enter();
}

void MetroEntrance::draw()
{
	// First the normal (debug) box
	Obstacle::draw();

	if (!highlighted)
		return;

	// The glow breathes slowly
	const float pulse = 0.7f + 0.3f * std::sin(graphics::getGlobalTime() / 120.0f);

	graphics::Brush glow;
	glow.fill_opacity = 0.0f;
	glow.outline_width = 3.0f;
	glow.outline_color[0] = 1.0f;
	glow.outline_color[1] = 0.85f;
	glow.outline_color[2] = 0.2f;

	// Several borders, each one bigger and fainter than the previous one, look like a glow
	const int layers = 5;
	for (int i = 0; i < layers; i++)
	{
		glow.outline_opacity = pulse * 0.8f * (1.0f - static_cast<float>(i) / layers);
		const float grow = i * 5.0f;
		graphics::drawRect(x, y, width + grow, height + grow, glow);
	}
}
