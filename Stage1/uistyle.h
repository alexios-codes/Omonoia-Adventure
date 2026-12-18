#pragma once
#include "config.h"
#include "graphics.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// The look of the user interface (inventory, kiosk window, messages, buttons): the same dark panel,
// white outlines and gold coin everywhere, so every window of the game looks like it belongs together.
namespace ui
{
	// Every character of the text takes a cell of this width, relative to the size of the text.
	// SGG itself does not use the width of the characters of the font: it spaces the letters by the
	// width of their picture, so spaces collapse and the text cannot be measured. That is why
	// drawText() below places each character in its own cell of this width: the text always looks
	// the same and its width is exactly characters * GLYPH_WIDTH * size.
	constexpr float GLYPH_WIDTH = 0.62f;

	// drawText() wants the lower left corner of the text. To centre a line of text vertically
	// around a point, its baseline is put this much (relative to the size) below that point.
	constexpr float BASELINE_OFFSET = 0.36f;

	inline float textWidth(const std::string& text, float size)
	{
		return static_cast<float>(text.size()) * GLYPH_WIDTH * size;
	}

	// Splits the text into lines that are not wider than max_width (words are never cut)
	inline std::vector<std::string> wrapText(const std::string& text, float size, float max_width)
	{
		std::vector<std::string> lines;
		std::istringstream words(text);
		std::string word;
		std::string line;

		while (words >> word)
		{
			const std::string longer = line.empty() ? word : line + " " + word;
			if (line.empty() || textWidth(longer, size) <= max_width)
			{
				line = longer;
			}
			else
			{
				lines.push_back(line);
				line = word;
			}
		}
		if (!line.empty())
			lines.push_back(line);

		return lines;
	}

	// Makes the UI font the current one (it costs nothing once the font is loaded).
	// If the font file is missing SGG silently draws NO text at all, so the first failure is
	// reported on the console.
	inline bool useFont()
	{
		const bool loaded = graphics::setFont(assetPath(UI_FONT));

		static bool warned = false;
		if (!loaded && !warned)
		{
			warned = true;
			std::cerr << "WARNING: font '" << assetPath(UI_FONT)
				<< "' could not be loaded, so no text will be drawn." << std::endl;
		}
		return loaded;
	}

	// A filled rectangle without outline
	inline graphics::Brush fillBrush(float r, float g, float b, float opacity = 1.0f)
	{
		graphics::Brush brush;
		brush.fill_color[0] = r;
		brush.fill_color[1] = g;
		brush.fill_color[2] = b;
		brush.fill_opacity = opacity;
		brush.outline_opacity = 0.0f;
		return brush;
	}

	// A rectangle with an outline (fill and outline are white, with the given opacities)
	inline graphics::Brush outlineBrush(float fill_opacity, float outline_opacity, float outline_width = 2.0f)
	{
		graphics::Brush brush;
		brush.fill_opacity = fill_opacity;
		brush.outline_opacity = outline_opacity;
		brush.outline_width = outline_width;
		return brush;
	}

	// Text with its lower left corner at (x, baseline_y). Each character is drawn in its own cell
	// (see GLYPH_WIDTH), so the result always has the width textWidth() says.
	inline void drawText(float x, float baseline_y, float size, const std::string& text,
		float r = 1.0f, float g = 1.0f, float b = 1.0f, float opacity = 1.0f)
	{
		useFont();
		const graphics::Brush brush = fillBrush(r, g, b, opacity);
		const float cell = GLYPH_WIDTH * size;

		for (size_t i = 0; i < text.size(); i++)
		{
			if (text[i] != ' ')
				graphics::drawText(x + i * cell, baseline_y, size, std::string(1, text[i]), brush);
		}
	}

	// Text centred on (cx, cy)
	inline void drawTextCentered(float cx, float cy, float size, const std::string& text,
		float r = 1.0f, float g = 1.0f, float b = 1.0f, float opacity = 1.0f)
	{
		drawText(cx - textWidth(text, size) / 2.0f, cy + size * BASELINE_OFFSET, size, text, r, g, b, opacity);
	}

	// The dark cover that dims the whole game behind a window
	inline void drawCover(float opacity = 0.55f)
	{
		graphics::drawRect(CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT,
			fillBrush(0.0f, 0.0f, 0.0f, opacity));
	}

	// The dark blue panel of the windows (the same as the inventory's). 'opacity' also fades the outline.
	inline void drawPanel(float cx, float cy, float width, float height, float opacity = 1.0f)
	{
		graphics::Brush panel;
		panel.fill_color[0] = 0.10f;
		panel.fill_color[1] = 0.12f;
		panel.fill_color[2] = 0.18f;
		panel.fill_opacity = 0.95f * opacity;
		panel.outline_color[0] = 0.85f;
		panel.outline_color[1] = 0.85f;
		panel.outline_color[2] = 0.85f;
		panel.outline_opacity = 0.9f * opacity;
		panel.outline_width = 2.0f;
		graphics::drawRect(cx, cy, width, height, panel);
	}

	// The gold coin: a disk with a ring inside it
	inline void drawCoin(float cx, float cy, float radius)
	{
		graphics::Brush coin;
		coin.fill_color[0] = 1.0f;
		coin.fill_color[1] = 0.82f;
		coin.fill_color[2] = 0.15f;
		coin.outline_color[0] = 0.75f;
		coin.outline_color[1] = 0.5f;
		coin.outline_color[2] = 0.05f;
		coin.outline_width = 3.0f;
		graphics::drawDisk(cx, cy, radius, coin);

		graphics::Brush ring;
		ring.fill_opacity = 0.0f;
		ring.outline_color[0] = 0.85f;
		ring.outline_color[1] = 0.62f;
		ring.outline_color[2] = 0.1f;
		ring.outline_width = 2.0f;
		graphics::drawDisk(cx, cy, radius * 0.55f, ring);
	}
}
