#include "kioskscreen.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <algorithm>
#include <string>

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
static const float SELL_BUTTON_WIDTH = 84.0f;
static const float CLOSE_BUTTON_WIDTH = 120.0f;
static const int MAX_OFFERS = 4;   // so the window always fits on the screen

KioskScreen::KioskScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages)
	: wallet(wallet), inventory(inventory), messages(messages),
	sell_buttons(INVENTORY_SLOTS, Button("SELL", SELL_BUTTON_WIDTH, BUTTON_HEIGHT)),
	close_button("CLOSE", CLOSE_BUTTON_WIDTH, BUTTON_HEIGHT)
{
}

void KioskScreen::init()
{
	for (auto& button : sell_buttons)
		button.init();
	close_button.init();
}

void KioskScreen::onShow()
{
	// A key that is already down when the window opens must not close it at once
	escape_was_down = graphics::getKeyState(graphics::SCANCODE_ESCAPE);
	layout();
}

void KioskScreen::layout()
{
	// One offer for every item of the inventory that the kiosk buys
	offers.clear();
	for (int slot = 0; slot < inventory.size() && static_cast<int>(offers.size()) < MAX_OFFERS; slot++)
	{
		const std::shared_ptr<Item> item = inventory.get(slot);
		if (item && item->canBeSold())
			offers.push_back({ slot, 0.0f });
	}

	// With nothing to sell the window still has one line (the "nothing to sell" text)
	const int rows = std::max(static_cast<int>(offers.size()), 1);
	const float rows_height = rows * ROW_HEIGHT + (rows - 1) * ROW_GAP;
	panel_height = PADDING + TITLE_HEIGHT + rows_height + FOOTER_GAP + BUTTON_HEIGHT + PADDING;
	panel_center_y = CANVAS_HIGHT / 2.0f;

	const float panel_top = panel_center_y - panel_height / 2.0f;
	const float rows_top = panel_top + PADDING + TITLE_HEIGHT;
	const float panel_right = CANVAS_WIDTH / 2.0f + PANEL_WIDTH / 2.0f;

	for (size_t i = 0; i < offers.size(); i++)
	{
		offers[i].center_y = rows_top + ROW_HEIGHT / 2.0f + i * (ROW_HEIGHT + ROW_GAP);
		sell_buttons[offers[i].slot].setPosition(panel_right - PADDING - 6.0f - SELL_BUTTON_WIDTH / 2.0f,
			offers[i].center_y);
	}

	close_button.setPosition(CANVAS_WIDTH / 2.0f,
		rows_top + rows_height + FOOTER_GAP + BUTTON_HEIGHT / 2.0f);
}

void KioskScreen::sell(int slot)
{
	const std::shared_ptr<Item> item = inventory.get(slot);
	if (!item || !item->canBeSold())
		return;

	const int price = item->getSellPrice();
	inventory.remove(slot);
	wallet.receiveCoins(price);
	messages.show("Sold " + item->getName() + " for " + std::to_string(price) + (price == 1 ? " coin!" : " coins!"));
}

void KioskScreen::update(float dt)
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

	// At most one item is sold per frame (the window is rebuilt after a sale)
	for (const Offer& offer : offers)
	{
		Button& button = sell_buttons[offer.slot];
		button.update(dt);
		if (button.isClicked())
		{
			sell(offer.slot);
			layout();
			return;
		}
	}
}

void KioskScreen::drawOffer(const Offer& offer) const
{
	const float row_left = CANVAS_WIDTH / 2.0f - PANEL_WIDTH / 2.0f + PADDING;
	const float row_width = PANEL_WIDTH - 2.0f * PADDING;

	// The line
	graphics::drawRect(row_left + row_width / 2.0f, offer.center_y, row_width, ROW_HEIGHT,
		ui::outlineBrush(0.06f, 0.3f));

	// The picture of the item, in a slot like the ones of the inventory
	const std::shared_ptr<Item> item = inventory.get(offer.slot);
	if (!item)
		return;

	const float icon_x = row_left + 6.0f + ICON_SIZE / 2.0f;
	graphics::drawRect(icon_x, offer.center_y, ICON_SIZE, ICON_SIZE, ui::outlineBrush(0.1f, 0.5f));
	if (!item->getIcon().empty())
	{
		graphics::Brush icon;
		icon.texture = assetPath(item->getIcon());
		icon.outline_opacity = 0.0f;
		graphics::drawRect(icon_x, offer.center_y, ICON_SIZE - 8.0f, ICON_SIZE - 8.0f, icon);
	}

	// The name and, under it, the price
	const float text_x = icon_x + ICON_SIZE / 2.0f + 14.0f;
	ui::drawText(text_x, offer.center_y - 4.0f, 18.0f, item->getName());
	ui::drawCoin(text_x + 8.0f, offer.center_y + 15.0f, 8.0f);
	ui::drawText(text_x + 24.0f, offer.center_y + 21.0f, 16.0f, "+" + std::to_string(item->getSellPrice()),
		1.0f, 0.82f, 0.15f);
}

void KioskScreen::draw()
{
	if (!isOpen())
		return;

	ui::drawCover();
	ui::drawPanel(CANVAS_WIDTH / 2.0f, panel_center_y, PANEL_WIDTH, panel_height);

	// Title and hint, like the inventory
	const float panel_left = CANVAS_WIDTH / 2.0f - PANEL_WIDTH / 2.0f;
	const float title_baseline = panel_center_y - panel_height / 2.0f + PADDING + 18.0f;
	ui::drawText(panel_left + PADDING, title_baseline, TITLE_SIZE, "KIOSK");

	const std::string hint = "[ESC] close";
	ui::drawText(panel_left + PANEL_WIDTH - PADDING - ui::textWidth(hint, HINT_SIZE), title_baseline,
		HINT_SIZE, hint, 1.0f, 1.0f, 1.0f, 0.6f);

	if (offers.empty())
	{
		const float row_center_y = panel_center_y - panel_height / 2.0f + PADDING + TITLE_HEIGHT + ROW_HEIGHT / 2.0f;
		ui::drawText(panel_left + PADDING + 8.0f, row_center_y + 6.0f, 18.0f, "Nothing to sell.", 1.0f, 1.0f, 1.0f, 0.8f);
	}

	for (const Offer& offer : offers)
	{
		drawOffer(offer);
		sell_buttons[offer.slot].draw();
	}

	close_button.draw();
}
