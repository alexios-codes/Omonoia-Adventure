#include "kioskscreen.h"
#include "config.h"

// The salesman's area: a square picture with the speech bubble next to it, and a gap below
static const float SALESMAN_AREA_HEIGHT = 84.0f;
static const float HEADER_GAP = 8.0f;

KioskScreen::KioskScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages)
	: ShopScreen("KIOSK", "SELL", "Nothing to sell."),
	wallet(wallet), inventory(inventory), messages(messages)
{
}

void KioskScreen::init()
{
	ShopScreen::init();
	salesman.init();
}

void KioskScreen::chooseWhatTheSalesmanSays()
{
	bool something_to_sell = false;
	std::string refusal;
	std::string refusal_thought;

	for (int slot = 0; slot < inventory.size(); slot++)
	{
		const std::shared_ptr<Item> item = inventory.get(slot);
		if (!item)
			continue;

		if (item->canBeSold())
			something_to_sell = true;
		else if (refusal.empty() && !item->getKioskReaction().empty())
		{
			refusal = item->getKioskReaction();
			refusal_thought = item->getKioskThought();
		}
	}

	thought.clear();
	if (something_to_sell)
	{
		// He is happy with what he sees: only the SELL option, no comment
		salesman.setSpeech("");
	}
	else if (!refusal.empty())
	{
		salesman.setSpeech(refusal);
		thought = refusal_thought;
	}
	else
	{
		salesman.setSpeech(KIOSK_GREETING);
	}
}

void KioskScreen::onOpened()
{
	// Decided once, when the window opens (it does not change after a sale)
	chooseWhatTheSalesmanSays();
}

void KioskScreen::onHide()
{
	if (!thought.empty())
		messages.show(thought);
	thought.clear();
}

std::vector<ShopScreen::Offer> KioskScreen::collectOffers() const
{
	// One offer for every item of the inventory that the kiosk buys (id = its slot)
	std::vector<Offer> offers;
	for (int slot = 0; slot < inventory.size(); slot++)
	{
		const std::shared_ptr<Item> item = inventory.get(slot);
		if (item && item->canBeSold())
			offers.push_back({ item->getIcon(), item->getName(), item->getSellPrice(), true, slot });
	}
	return offers;
}

void KioskScreen::onOfferChosen(const Offer& offer)
{
	const std::shared_ptr<Item> item = inventory.get(offer.id);
	if (!item || !item->canBeSold())
		return;

	const int price = item->getSellPrice();
	inventory.remove(offer.id);
	wallet.receiveCoins(price);
	messages.show("Sold " + item->getName() + " for " + std::to_string(price) + (price == 1 ? " coin!" : " coins!"));
}

float KioskScreen::headerHeight() const
{
	return SALESMAN_AREA_HEIGHT + HEADER_GAP;
}

void KioskScreen::drawHeader(float left, float top, float width)
{
	salesman.setArea(left, top, width, SALESMAN_AREA_HEIGHT);
	salesman.draw();
}
