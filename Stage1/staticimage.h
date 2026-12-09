#pragma once
#include "gameobject.h"
#include "graphics.h"
#include <string>

// A non-interactive picture drawn at a fixed place of the canvas
// (title screen, story slides, location backgrounds, buttons, ...).
class StaticImage : public GameObject
{
	float x;
	float y;
	float width;
	float height;
	graphics::Brush brush;

public:
	// texture_file is a file name inside the assets folder
	StaticImage(const std::string& texture_file, float center_x, float center_y,
		float width, float height, bool outline = true);

	void init() override;
	void update(float dt) override;
	void draw() override;
};
