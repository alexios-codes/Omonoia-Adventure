#include "inventoryscreen.h"
#include "config.h"
#include "graphics.h"
#include <string>

// Layout of the window, in canvas units
static const float SLOT_SIZE = 76.0f;
static const float SLOT_GAP = 10.0f;
static const float PADDING = 22.0f;
static const float TITLE_HEIGHT = 38.0f;
static const float TITLE_SIZE = 22.0f;
static const float HINT_SIZE = 16.0f;
static const float DIGIT_WIDTH = 0.6f;   // width of a character of the font, relative to its size

InventoryScreen::InventoryScreen(const Inventory& inventory)
	: inventory(inventory)
{
}

void InventoryScreen::init()
{
}

void InventoryScreen::update(float)
{
}

void InventoryScreen::draw()
{
	if (!isOpen())
		return;

	const int slot_count = inventory.size();

	// Dark cover over the whole game
	graphics::Brush cover;
	cover.fill_color[0] = 0.0f;
	cover.fill_color[1] = 0.0f;
	cover.fill_color[2] = 0.0f;
	cover.fill_opacity = 0.55f;
	cover.outline_opacity = 0.0f;
	graphics::drawRect(CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT, cover);

	// The panel, in the centre of the screen
	const float panel_width = slot_count * SLOT_SIZE + (slot_count - 1) * SLOT_GAP + 2.0f * PADDING;
	const float panel_height = TITLE_HEIGHT + SLOT_SIZE + 2.0f * PADDING;
	const float panel_left = CANVAS_WIDTH / 2.0f - panel_width / 2.0f;
	const float panel_top = CANVAS_HIGHT / 2.0f - panel_height / 2.0f;

	graphics::Brush panel;
	panel.fill_color[0] = 0.10f;
	panel.fill_color[1] = 0.12f;
	panel.fill_color[2] = 0.18f;
	panel.fill_opacity = 0.95f;
	panel.outline_color[0] = 0.85f;
	panel.outline_color[1] = 0.85f;
	panel.outline_color[2] = 0.85f;
	panel.outline_opacity = 0.9f;
	panel.outline_width = 2.0f;
	graphics::drawRect(CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, panel_width, panel_height, panel);

	// The slots, in one row
	const float row_center_y = panel_top + PADDING + TITLE_HEIGHT + SLOT_SIZE / 2.0f;
	for (int i = 0; i < slot_count; i++)
	{
		const float slot_center_x = panel_left + PADDING + SLOT_SIZE / 2.0f + i * (SLOT_SIZE + SLOT_GAP);

		graphics::Brush slot;
		slot.fill_color[0] = 1.0f;
		slot.fill_color[1] = 1.0f;
		slot.fill_color[2] = 1.0f;
		slot.fill_opacity = 0.1f;
		slot.outline_color[0] = 1.0f;
		slot.outline_color[1] = 1.0f;
		slot.outline_color[2] = 1.0f;
		slot.outline_opacity = 0.5f;
		slot.outline_width = 2.0f;
		graphics::drawRect(slot_center_x, row_center_y, SLOT_SIZE, SLOT_SIZE, slot);

		// The picture of the item (empty slots show nothing)
		const std::shared_ptr<Item> item = inventory.get(i);
		if (item && !item->getIcon().empty())
		{
			graphics::Brush icon;
			icon.texture = assetPath(item->getIcon());
			icon.outline_opacity = 0.0f;
			graphics::drawRect(slot_center_x, row_center_y, SLOT_SIZE - 12.0f, SLOT_SIZE - 12.0f, icon);
		}
	}

	// Title and hint (the font is set every time, it costs nothing once it is loaded)
	graphics::setFont(assetPath(UI_FONT));

	graphics::Brush text;
	text.fill_color[0] = 1.0f;
	text.fill_color[1] = 1.0f;
	text.fill_color[2] = 1.0f;
	text.outline_opacity = 0.0f;

	const float title_baseline = panel_top + PADDING + 18.0f;
	graphics::drawText(panel_left + PADDING, title_baseline, TITLE_SIZE, "INVENTORY", text);

	// The hint is aligned to the right edge of the panel (all the characters have the same width)
	const std::string hint = "[I] close";
	const float hint_width = hint.size() * DIGIT_WIDTH * HINT_SIZE;
	text.fill_opacity = 0.6f;
	graphics::drawText(panel_left + panel_width - PADDING - hint_width, title_baseline, HINT_SIZE, hint, text);
}