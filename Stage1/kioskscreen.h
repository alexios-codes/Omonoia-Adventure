#pragma once
#include "shopscreen.h"
#include "salesman.h"
#include "wallet.h"
#include "inventory.h"
#include "messageboard.h"
#include <string>
#include <vector>

// The window of the kiosk: it lists the things of the inventory that the kiosk buys
// (the items whose getSellPrice() is more than 0) and each one has a SELL button that
// removes the item from the inventory and gives its price to the wallet.
// The salesman, at the top of the window, comments on what the player carries:
//   - something that can be sold: he says nothing
//   - something he refuses (the dirty bottle): he says what the item says (getKioskReaction)
//   - nothing special: he says what he buys
// After the window closes, if he refused an item, the player thinks about it (getKioskThought).
// It is opened by the Game when the player clicks on the kiosk, and closed with the
// CLOSE button or the Escape key.
class KioskScreen : public ShopScreen
{
	Wallet& wallet;
	Inventory& inventory;
	MessageBoard& messages;
	Salesman salesman;

	// What the player says to himself when the window closes ("" = nothing)
	std::string thought;

	void chooseWhatTheSalesmanSays();

protected:
	std::vector<Offer> collectOffers() const override;
	void onOfferChosen(const Offer& offer) override;
	void onOpened() override;
	void onHide() override;
	float headerHeight() const override;
	void drawHeader(float left, float top, float width) override;

public:
	KioskScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages);

	void init() override;
};
