#include "homelessmanscreen.h"
#include "config.h"

HomelessManScreen::HomelessManScreen(Wallet& wallet, MessageBoard& messages)
	: ShopScreen("HOMELESS MAN", "GIVE", "", 1),
	wallet(wallet), messages(messages)
{
}

std::vector<ShopScreen::Offer> HomelessManScreen::collectOffers() const
{
	return { { "coin.png", "Give coin", BEGGAR_GIFT, false, 0 } };
}

void HomelessManScreen::onOfferChosen(const Offer&)
{
	if (!wallet.spendCoins(BEGGAR_GIFT))
	{
		messages.show("You don't have any coins!");
		return;
	}

	messages.show("Thank you!");
}
