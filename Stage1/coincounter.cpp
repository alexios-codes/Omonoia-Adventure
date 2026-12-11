#include "coincounter.h"
#include "config.h"
#include "graphics.h"
#include <string>

// Layout of the counter, in canvas units
static const float MARGIN = 12.0f;        // distance from the edges of the screen
static const float PANEL_HEIGHT = 48.0f;
static const float TEXT_SIZE = 26.0f;     // height of the digits
static const float DIGIT_WIDTH = 0.6f;    // width of a digit of the font, relative to its size
static const float COIN_RADIUS = 14.0f;
static const float PANEL_OPACITY = 0.0f; // 0 = no background at all, 1 = solid black

CoinCounter::CoinCounter(const Wallet& wallet)
	: wallet(wallet)
{
}

void CoinCounter::init()
{
}

void CoinCounter::update(float)
{
}

void CoinCounter::draw()
{
	const std::string text = std::to_string(wallet.getCoins());

	// The font has digits of equal width, so the size of the panel follows the number of digits
	// and its right edge always stays at the same place
	const float text_width = text.size() * DIGIT_WIDTH * TEXT_SIZE;
	const float panel_width = 58.0f + text_width;
	const float panel_left = CANVAS_WIDTH - MARGIN - panel_width;
	const float center_y = MARGIN + PANEL_HEIGHT / 2.0f;

	// Background of the counter: by default there is none, the coin and the number sit directly
	// on the picture. Raise PANEL_OPACITY to get a dark see-through panel.
	if (PANEL_OPACITY > 0.0f)
	{
		graphics::Brush panel;
		panel.fill_color[0] = 0.0f;
		panel.fill_color[1] = 0.0f;
		panel.fill_color[2] = 0.0f;
		panel.fill_opacity = PANEL_OPACITY;
		panel.outline_opacity = 0.0f;
		graphics::drawRect(panel_left + panel_width / 2.0f, center_y, panel_width, PANEL_HEIGHT, panel);
	}

	// The coin: a gold disk with a ring inside it
	graphics::Brush coin;
	coin.fill_color[0] = 1.0f;
	coin.fill_color[1] = 0.82f;
	coin.fill_color[2] = 0.15f;
	coin.outline_color[0] = 0.75f;
	coin.outline_color[1] = 0.5f;
	coin.outline_color[2] = 0.05f;
	coin.outline_width = 3.0f;
	graphics::drawDisk(panel_left + 26.0f, center_y, COIN_RADIUS, coin);

	graphics::Brush ring;
	ring.fill_opacity = 0.0f;
	ring.outline_color[0] = 0.85f;
	ring.outline_color[1] = 0.62f;
	ring.outline_color[2] = 0.1f;
	ring.outline_width = 2.0f;
	graphics::drawDisk(panel_left + 26.0f, center_y, COIN_RADIUS * 0.55f, ring);

	// The number. The font is set here every time, which costs nothing once it is loaded,
	// so other parts of the game can use other fonts without breaking the counter.
	graphics::setFont(assetPath(UI_FONT));
	graphics::Brush number;
	number.fill_color[0] = 1.0f;
	number.fill_color[1] = 1.0f;
	number.fill_color[2] = 1.0f;
	number.outline_opacity = 0.0f;

	// drawText wants the lower left corner of the text, so it is placed lower than the centre.
	// A dark copy of the number, a little lower and to the right, keeps it readable on any picture.
	const float text_x = panel_left + 50.0f;
	const float text_y = center_y + TEXT_SIZE * 0.36f;
	graphics::Brush shadow = number;
	shadow.fill_color[0] = 0.0f;
	shadow.fill_color[1] = 0.0f;
	shadow.fill_color[2] = 0.0f;
	shadow.fill_opacity = 0.75f;
	graphics::drawText(text_x + 2.0f, text_y + 2.0f, TEXT_SIZE, text, shadow);
	graphics::drawText(text_x, text_y, TEXT_SIZE, text, number);
}