#include "coincounter.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <string>

// Layout of the counter, in canvas units
static const float MARGIN = 12.0f;        // distance from the edges of the screen
static const float PANEL_HEIGHT = 48.0f;
static const float TEXT_SIZE = 26.0f;     // height of the digits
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
	const float text_width = ui::textWidth(text, TEXT_SIZE);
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
	ui::drawCoin(panel_left + 26.0f, center_y, COIN_RADIUS);

	// The number
	// drawText wants the lower left corner of the text, so it is placed lower than the centre.
	// A dark copy of the number, a little lower and to the right, keeps it readable on any picture.
	const float text_x = panel_left + 50.0f;
	const float text_y = center_y + TEXT_SIZE * 0.36f;
	ui::drawText(text_x + 2.0f, text_y + 2.0f, TEXT_SIZE, text, 0.0f, 0.0f, 0.0f, 0.75f);
	ui::drawText(text_x, text_y, TEXT_SIZE, text);
}