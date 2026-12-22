#include "homelessmanscreen.h"
#include "ticket.h"
#include "tunnelkey.h"
#include "config.h"

HomelessManScreen::HomelessManScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages)
	: ShopScreen("HOMELESS MAN", "GIVE", "", 1),
	wallet(wallet), inventory(inventory), messages(messages)
{
}

std::vector<ShopScreen::Offer> HomelessManScreen::collectOffers() const
{
	return { { "coin.png", "Give coin", BEGGAR_GIFT, false, 0 } };
}

HomelessManScreen::Reward HomelessManScreen::rewardFor(int gift_number)
{
	switch (gift_number)
	{
	case 1:
		return { std::make_shared<Ticket>(), "Thank you, kid. Here, take this ticket.", MESSAGE_DURATION_MS };
	case 2:
		return { std::make_shared<TunnelKey>(),
			"You know, I used to work in the metro tunnels. Here, have this key.", 5000.0f };
	default:
		return { nullptr, "Thank you!", MESSAGE_DURATION_MS };
	}
}

void HomelessManScreen::onOfferChosen(const Offer&)
{
	if (!wallet.canAfford(BEGGAR_GIFT))
	{
		messages.show("You don't have any coins!");
		return;
	}

	const Reward reward = rewardFor(gifts_received + 1);

	// The coin is not taken if there is no room for what he gives back
	if (reward.item && inventory.isFull())
	{
		messages.show("Your inventory is full!");
		return;
	}

	wallet.spendCoins(BEGGAR_GIFT);
	gifts_received++;

	if (reward.item)
		inventory.add(reward.item);
	messages.show(reward.speech, reward.speech_ms);
}
