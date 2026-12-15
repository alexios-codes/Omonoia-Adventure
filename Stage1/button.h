#pragma once
#include "gameobject.h"
#include <string>

// A clickable rectangle with a label, used by the windows of the game (SELL, CLOSE...).
// It brightens while the mouse is over it. A window places it with setPosition(), calls
// update() every frame and asks isClicked().
class Button : public GameObject
{
	std::string label;
	float x = 0.0f;   // centre
	float y = 0.0f;
	float width;
	float height;
	bool hovered = false;
	bool clicked = false;

	// An optional colour of the button (e.g. green for the right answer of the quiz)
	bool tinted = false;
	float tint[3] = { 1.0f, 1.0f, 1.0f };

public:
	Button(std::string label, float width, float height);

	void setPosition(float center_x, float center_y) { x = center_x; y = center_y; }

	void setLabel(const std::string& new_label) { label = new_label; }

	// Colours the button (r, g, b from 0 to 1) until clearTint() is called
	void setTint(float r, float g, float b)
	{
		tinted = true;
		tint[0] = r;
		tint[1] = g;
		tint[2] = b;
	}
	void clearTint() { tinted = false; }

	// True if the left button was pressed over it during the last update
	bool isClicked() const { return clicked; }

	void init() override;
	void update(float dt) override;
	void draw() override;
};
