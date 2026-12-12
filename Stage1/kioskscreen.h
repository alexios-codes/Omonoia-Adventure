#pragma once
#include "overlay.h"
#include "button.h"
#include "wallet.h"
#include "inventory.h"
#include "messageboard.h"
#include <vector>

// The window of the kiosk: it lists the things of the inventory that the kiosk buys
// (the items whose getSellPrice() is more than 0) and each one has a SELL button that
// removes the item from the inventory and gives its price to the wallet.
// It is opened by the Game when the player clicks on the kiosk, and closed with the
// CLOSE button or the Escape key.
class KioskScreen : public Overlay
{
	Wallet& wallet;
	Inventory& inventory;
	MessageBoard& messages;

	// One line of the window: an item of the inventory that can be sold
	struct Offer
	{
		int slot;
		float center_y;
	};
	std::vector<Offer> offers;

	// Geometry of the panel (computed by layout(), the panel grows with the offers)
	float panel_center_y = 0.0f;
	float panel_height = 0.0f;

	std::vector<Button> sell_buttons;   // one for every slot of the inventory, used by the offers
	Button close_button;
	bool escape_was_down = false;       // to react once per press of the Escape key

	void layout();
	void sell(int slot);
	void drawOffer(const Offer& offer) const;

protected:
	void onShow() override;

public:
	KioskScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages);

	void init() override;
	void update(float dt) override;
	void draw() override;   // draws nothing while it is closed
};
