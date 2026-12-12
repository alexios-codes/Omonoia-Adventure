#pragma once
#include "overlay.h"
#include "button.h"
#include <string>
#include <vector>

// Base class of the windows where the player sells or buys something (the kiosk, the ticket
// machine...). It draws the panel, the title, the lines of offers (picture, name, price and an
// action button) and the CLOSE button, and it closes with the Escape key.
// A derived class only says WHAT is offered (collectOffers) and WHAT happens when a line is
// chosen (onOfferChosen). It can also put something above the lines (drawHeader).
class ShopScreen : public Overlay
{
public:
	// One line of the window
	struct Offer
	{
		std::string icon;   // picture file (inside the assets folder), can be empty
		std::string name;
		int price;
		bool pays_player;   // true: the player RECEIVES the coins (+N), false: the player PAYS them (-N)
		int id;             // free for the derived class (e.g. the inventory slot of the item)
	};

private:
	std::string title;
	std::string empty_text;   // shown when there is nothing offered
	int max_offers;           // so the window always fits on the screen

	std::vector<Offer> offers;
	std::vector<Button> buttons;   // one for every possible line
	Button close_button;
	bool escape_was_down = false;  // to react once per press of the Escape key

	// Geometry of the panel (computed by layout(), the panel grows with the offers)
	float panel_center_y = 0.0f;
	float panel_height = 0.0f;
	float header_top = 0.0f;
	std::vector<float> row_centers;

	void layout();
	void drawOffer(size_t index) const;

protected:
	ShopScreen(std::string title, std::string button_label, std::string empty_text, int max_offers = 4);

	// The lines of the window, from the current state of the game
	virtual std::vector<Offer> collectOffers() const = 0;

	// The action button of a line was clicked. The window is rebuilt afterwards.
	virtual void onOfferChosen(const Offer& offer) = 0;

	// Called when the window opens, before it is built
	virtual void onOpened() {}

	// Free space between the title and the lines, for the derived class to draw on
	virtual float headerHeight() const { return 0.0f; }
	virtual void drawHeader(float /*left*/, float /*top*/, float /*width*/) {}

	void onShow() override;

public:
	void init() override;
	void update(float dt) override;
	void draw() override;   // draws nothing while it is closed
};
