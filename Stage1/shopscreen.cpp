#include "shopscreen.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <algorithm>

// Layout of the window, in canvas units (the same style as the inventory)
static const float PANEL_WIDTH = 440.0f;
static const float PADDING = 22.0f;
static const float TITLE_HEIGHT = 38.0f;
static const float TITLE_SIZE = 22.0f;
static const float HINT_SIZE = 16.0f;
static const float ROW_HEIGHT = 56.0f;
static const float ROW_GAP = 8.0f;
static const float ICON_SIZE = 44.0f;
static const float FOOTER_GAP = 16.0f;
static const float BUTTON_HEIGHT = 34.0f;
static const float ACTION_BUTTON_WIDTH = 84.0f;
static const float CLOSE_BUTTON_WIDTH = 120.0f;

ShopScreen::ShopScreen(std::string title, std::string button_label, std::string empty_text, int max_offers)
	: title(std::move(title)), empty_text(std::move(empty_text)), max_offers(max_offers),
	buttons(max_offers, Button(button_label, ACTION_BUTTON_WIDTH, BUTTON_HEIGHT)),
	close_button("CLOSE", CLOSE_BUTTON_WIDTH, BUTTON_HEIGHT)
{
}

void ShopScreen::init()
{
	for (auto& button : buttons)
		button.init();
	close_button.init();
}

void ShopScreen::onShow()
{
	// A key that is already down when the window opens must not close it at once
	escape_was_down = graphics::getKeyState(graphics::SCANCODE_ESCAPE);
	onOpened();
	layout();
}

void ShopScreen::layout()
{
	offers = collectOffers();
	if (static_cast<int>(offers.size()) > max_offers)
		offers.resize(max_offers);

	// With nothing offered the window still has one line (the "nothing" text)
	const int rows = std::max(static_cast<int>(offers.size()), 1);
	const float rows_height = rows * ROW_HEIGHT + (rows - 1) * ROW_GAP;
	const float header_height = headerHeight();
	panel_height = PADDING + TITLE_HEIGHT + header_height + rows_height + FOOTER_GAP + BUTTON_HEIGHT + PADDING;
	panel_center_y = CANVAS_HIGHT / 2.0f;

	const float panel_top = panel_center_y - panel_height / 2.0f;
	header_top = panel_top + PADDING + TITLE_HEIGHT;
	const float rows_top = header_top + header_height;
	const float panel_right = CANVAS_WIDTH / 2.0f + PANEL_WIDTH / 2.0f;

	row_centers.clear();
	for (size_t i = 0; i < offers.size(); i++)
	{
		const float center_y = rows_top + ROW_HEIGHT / 2.0f + i * (ROW_HEIGHT + ROW_GAP);
		row_centers.push_back(center_y);
		buttons[i].setPosition(panel_right - PADDING - 6.0f - ACTION_BUTTON_WIDTH / 2.0f, center_y);
	}

	close_button.setPosition(CANVAS_WIDTH / 2.0f,
		rows_top + rows_height + FOOTER_GAP + BUTTON_HEIGHT / 2.0f);
}

void ShopScreen::update(float dt)
{
	if (!isOpen())
		return;

	// Escape closes the window (only on the frame the key goes down)
	const bool escape_is_down = graphics::getKeyState(graphics::SCANCODE_ESCAPE);
	const bool escape_pressed = escape_is_down && !escape_was_down;
	escape_was_down = escape_is_down;
	if (escape_pressed)
	{
		hide();
		return;
	}

	close_button.update(dt);
	if (close_button.isClicked())
	{
		hide();
		return;
	}

	// At most one line is used per frame (the window is rebuilt afterwards)
	for (size_t i = 0; i < offers.size(); i++)
	{
		buttons[i].update(dt);
		if (buttons[i].isClicked())
		{
			const Offer chosen = offers[i];
			onOfferChosen(chosen);
			layout();
			return;
		}
	}
}

void ShopScreen::drawOffer(size_t index) const
{
	const Offer& offer = offers[index];
	const float center_y = row_centers[index];
	const float row_left = CANVAS_WIDTH / 2.0f - PANEL_WIDTH / 2.0f + PADDING;
	const float row_width = PANEL_WIDTH - 2.0f * PADDING;

	// The line
	graphics::drawRect(row_left + row_width / 2.0f, center_y, row_width, ROW_HEIGHT,
		ui::outlineBrush(0.06f, 0.3f));

	// The picture, in a slot like the ones of the inventory
	const float icon_x = row_left + 6.0f + ICON_SIZE / 2.0f;
	graphics::drawRect(icon_x, center_y, ICON_SIZE, ICON_SIZE, ui::outlineBrush(0.1f, 0.5f));
	if (!offer.icon.empty())
	{
		graphics::Brush icon;
		icon.texture = assetPath(offer.icon);
		icon.outline_opacity = 0.0f;
		graphics::drawRect(icon_x, center_y, ICON_SIZE - 8.0f, ICON_SIZE - 8.0f, icon);
	}

	// The name and, under it, the price (gold + when the player earns, light red - when he pays)
	const float text_x = icon_x + ICON_SIZE / 2.0f + 14.0f;
	ui::drawText(text_x, center_y - 4.0f, 18.0f, offer.name);
	ui::drawCoin(text_x + 8.0f, center_y + 15.0f, 8.0f);
	if (offer.pays_player)
		ui::drawText(text_x + 24.0f, center_y + 21.0f, 16.0f, "+" + std::to_string(offer.price), 1.0f, 0.82f, 0.15f);
	else
		ui::drawText(text_x + 24.0f, center_y + 21.0f, 16.0f, "-" + std::to_string(offer.price), 1.0f, 0.55f, 0.45f);
}

void ShopScreen::draw()
{
	if (!isOpen())
		return;

	ui::drawCover();
	ui::drawPanel(CANVAS_WIDTH / 2.0f, panel_center_y, PANEL_WIDTH, panel_height);

	// Title and hint, like the inventory
	const float panel_left = CANVAS_WIDTH / 2.0f - PANEL_WIDTH / 2.0f;
	const float title_baseline = panel_center_y - panel_height / 2.0f + PADDING + 18.0f;
	ui::drawText(panel_left + PADDING, title_baseline, TITLE_SIZE, title);

	const std::string hint = "[ESC] close";
	ui::drawText(panel_left + PANEL_WIDTH - PADDING - ui::textWidth(hint, HINT_SIZE), title_baseline,
		HINT_SIZE, hint, 1.0f, 1.0f, 1.0f, 0.6f);

	if (headerHeight() > 0.0f)
		drawHeader(panel_left + PADDING, header_top, PANEL_WIDTH - 2.0f * PADDING);

	if (offers.empty())
	{
		const float row_center_y = header_top + headerHeight() + ROW_HEIGHT / 2.0f;
		ui::drawText(panel_left + PADDING + 8.0f, row_center_y + 6.0f, 18.0f, empty_text, 1.0f, 1.0f, 1.0f, 0.8f);
	}

	for (size_t i = 0; i < offers.size(); i++)
	{
		drawOffer(i);
		buttons[i].draw();
	}

	close_button.draw();
}
