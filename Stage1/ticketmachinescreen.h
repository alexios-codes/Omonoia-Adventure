#pragma once
#include "shopscreen.h"
#include "wallet.h"
#include "inventory.h"
#include "messageboard.h"
#include <vector>

// The window of a ticket machine: one line, the ticket, with a BUY button that takes
// TICKET_PRICE coins from the wallet and puts a ticket in the inventory.
// Same look as the kiosk. It is opened by the Game when the player clicks on a ticket machine.
class TicketMachineScreen : public ShopScreen
{
	Wallet& wallet;
	Inventory& inventory;
	MessageBoard& messages;

protected:
	std::vector<Offer> collectOffers() const override;
	void onOfferChosen(const Offer& offer) override;

public:
	TicketMachineScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages);
};
