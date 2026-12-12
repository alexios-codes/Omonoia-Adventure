#pragma once
#include "shopscreen.h"
#include "wallet.h"
#include "messageboard.h"
#include <vector>

// The window of the homeless man: one line, "Give coin", with a GIVE button that takes
// BEGGAR_GIFT coins from the wallet and shows a thank you. It can be done as many times as
// the player has coins. Same look as the kiosk. It is opened by the Game when the player
// clicks on the homeless man.
class HomelessManScreen : public ShopScreen
{
	Wallet& wallet;
	MessageBoard& messages;

protected:
	std::vector<Offer> collectOffers() const override;
	void onOfferChosen(const Offer& offer) override;

public:
	HomelessManScreen(Wallet& wallet, MessageBoard& messages);
};
