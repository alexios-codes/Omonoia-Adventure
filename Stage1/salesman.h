#pragma once
#include "gameobject.h"
#include <string>
#include <vector>

// The salesman of the kiosk: his picture and, next to it, a speech bubble with what he says.
// With an empty speech only the picture is drawn.
// The window that shows him places him with setArea() and sets what he says with setSpeech().
class Salesman : public GameObject
{
	std::string speech;

	// The rectangle where he is drawn (left, top, size), in canvas units
	float left = 0.0f;
	float top = 0.0f;
	float width = 0.0f;
	float height = 0.0f;

	// Splits the text into lines that are not wider than max_width
	static std::vector<std::string> wrap(const std::string& text, float size, float max_width);

public:
	void setArea(float area_left, float area_top, float area_width, float area_height)
	{
		left = area_left;
		top = area_top;
		width = area_width;
		height = area_height;
	}

	void setSpeech(const std::string& text) { speech = text; }

	void init() override;
	void update(float dt) override;
	void draw() override;
};
