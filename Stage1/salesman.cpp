#include "salesman.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <algorithm>
#include <sstream>

static const char* SALESMAN_PICTURE = "salesman.png";
static const float BUBBLE_GAP = 14.0f;
static const float BUBBLE_PADDING = 12.0f;
static const float SPEECH_SIZE = 16.0f;
static const float LINE_HEIGHT = SPEECH_SIZE * 1.3f;

void Salesman::init()
{
}

void Salesman::update(float)
{
}

std::vector<std::string> Salesman::wrap(const std::string& text, float size, float max_width)
{
	std::vector<std::string> lines;
	std::istringstream words(text);
	std::string word;
	std::string line;

	while (words >> word)
	{
		const std::string longer = line.empty() ? word : line + " " + word;
		if (line.empty() || ui::textWidth(longer, size) <= max_width)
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

void Salesman::draw()
{
	const float center_y = top + height / 2.0f;

	// His picture, in a frame like the slots of the inventory (a square as high as the area)
	const float picture_size = height;
	const float picture_x = left + picture_size / 2.0f;
	graphics::drawRect(picture_x, center_y, picture_size, picture_size, ui::outlineBrush(0.1f, 0.5f));

	graphics::Brush picture;
	picture.texture = assetPath(SALESMAN_PICTURE);
	picture.outline_opacity = 0.0f;
	graphics::drawRect(picture_x, center_y, picture_size - 8.0f, picture_size - 8.0f, picture);

	if (speech.empty())
		return;

	// The speech bubble, as high as its lines
	const float bubble_left = left + picture_size + BUBBLE_GAP;
	const float bubble_width = width - picture_size - BUBBLE_GAP;
	const std::vector<std::string> lines = wrap(speech, SPEECH_SIZE, bubble_width - 2.0f * BUBBLE_PADDING);
	const float bubble_height = lines.size() * LINE_HEIGHT + 2.0f * BUBBLE_PADDING;

	graphics::drawRect(bubble_left + bubble_width / 2.0f, center_y, bubble_width, bubble_height,
		ui::outlineBrush(0.14f, 0.8f));

	const float first_line_center = center_y - bubble_height / 2.0f + BUBBLE_PADDING + LINE_HEIGHT / 2.0f;
	for (size_t i = 0; i < lines.size(); i++)
		ui::drawText(bubble_left + BUBBLE_PADDING,
			first_line_center + i * LINE_HEIGHT + SPEECH_SIZE * ui::BASELINE_OFFSET,
			SPEECH_SIZE, lines[i]);
}
