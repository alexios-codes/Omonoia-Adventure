#include "button.h"
#include "graphics.h"
#include "uistyle.h"
#include <cmath>

Button::Button(std::string label, float width, float height)
	: label(std::move(label)), width(width), height(height)
{
}

void Button::init()
{
}

void Button::update(float)
{
	graphics::MouseState mouse;
	graphics::getMouseState(mouse);

	// The mouse position is converted from window to canvas coordinates
	const float mouse_x = graphics::windowToCanvasX(mouse.cur_pos_x);
	const float mouse_y = graphics::windowToCanvasY(mouse.cur_pos_y);

	hovered = std::fabs(mouse_x - x) <= width / 2.0f && std::fabs(mouse_y - y) <= height / 2.0f;
	clicked = hovered && mouse.button_left_pressed;
}

void Button::draw()
{
	graphics::Brush brush = ui::outlineBrush(hovered ? 0.28f : 0.10f, hovered ? 1.0f : 0.5f);
	if (tinted)
	{
		for (int i = 0; i < 3; i++)
		{
			brush.fill_color[i] = tint[i];
			brush.outline_color[i] = tint[i];
		}
		brush.fill_opacity = 0.45f;
		brush.outline_opacity = 1.0f;
	}
	graphics::drawRect(x, y, width, height, brush);
	ui::drawTextCentered(x, y, height * 0.45f, label);
}
