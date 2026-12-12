#include "messageboard.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <algorithm>

// Layout of the message, in canvas units
static const float PANEL_HEIGHT = 46.0f;
static const float PANEL_PADDING = 24.0f;
static const float BOTTOM_MARGIN = 20.0f;
static const float TEXT_SIZE = 20.0f;
static const float FADE_MS = 250.0f;   // duration of the fade in and of the fade out

void MessageBoard::show(const std::string& message, float duration_ms)
{
	text = message;
	duration = duration_ms;
	elapsed = 0.0f;
	showing = !text.empty();
}

void MessageBoard::init()
{
	showing = false;
}

void MessageBoard::update(float dt)
{
	if (!showing)
		return;

	elapsed += dt;
	if (elapsed >= duration)
		showing = false;
}

void MessageBoard::draw()
{
	if (!showing)
		return;

	// 0 -> 1 while it appears, 1 -> 0 while it disappears
	const float fade_in = std::min(elapsed / FADE_MS, 1.0f);
	const float fade_out = std::min((duration - elapsed) / FADE_MS, 1.0f);
	const float opacity = std::max(std::min(fade_in, fade_out), 0.0f);

	const float panel_width = ui::textWidth(text, TEXT_SIZE) + 2.0f * PANEL_PADDING;
	const float center_x = CANVAS_WIDTH / 2.0f;
	const float center_y = CANVAS_HIGHT - BOTTOM_MARGIN - PANEL_HEIGHT / 2.0f;

	ui::drawPanel(center_x, center_y, panel_width, PANEL_HEIGHT, opacity);
	ui::drawTextCentered(center_x, center_y, TEXT_SIZE, text, 1.0f, 1.0f, 1.0f, opacity);
}
