#pragma once
#include "shopscreen.h"
#include "wallet.h"
#include "inventory.h"
#include "messageboard.h"
#include <memory>
#include <string>
#include <vector>

// The window of the homeless man: one line, "Give coin", with a GIVE button that takes
// BEGGAR_GIFT coins from the wallet. He gives something back for the first two gifts: a metro
// ticket, and then the key of the tunnels. After that he only says thank you.
// Same look as the kiosk. It is opened by the Game when the player clicks on the homeless man.
class HomelessManScreen : public ShopScreen
{
	// What he does after a gift: what he says and, maybe, what he gives
	struct Reward
	{
		std::shared_ptr<Item> item;   // nullptr = he gives nothing
		std::string speech;
		float speech_ms;              // how long the speech stays on the screen
	};

	Wallet& wallet;
	Inventory& inventory;
	MessageBoard& messages;
	int gifts_received = 0;

	// The reward for the gift with this number (1 = the first one)
	static Reward rewardFor(int gift_number);

protected:
	std::vector<Offer> collectOffers() const override;
	void onOfferChosen(const Offer& offer) override;

public:
	HomelessManScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages);

	// For a new game: he has not received anything yet
	void reset() { gifts_received = 0; }
};
