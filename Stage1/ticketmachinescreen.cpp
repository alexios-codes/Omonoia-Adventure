#include "ticketmachinescreen.h"
#include "ticket.h"
#include "config.h"
#include <memory>
#include <string>

TicketMachineScreen::TicketMachineScreen(Wallet& wallet, Inventory& inventory, MessageBoard& messages)
	: ShopScreen("TICKET MACHINE", "BUY", "", 1),
	wallet(wallet), inventory(inventory), messages(messages)
{
}

std::vector<ShopScreen::Offer> TicketMachineScreen::collectOffers() const
{
	const Ticket ticket;
	return { { ticket.getIcon(), ticket.getName(), TICKET_PRICE, false, 0 } };
}

void TicketMachineScreen::onOfferChosen(const Offer&)
{
	if (!wallet.canAfford(TICKET_PRICE))
	{
		messages.show("Ticket costs " + std::to_string(TICKET_PRICE) + " coins");
		return;
	}

	if (inventory.isFull())
	{
		messages.show("Your inventory is full!");
		return;
	}

	wallet.spendCoins(TICKET_PRICE);
	inventory.add(std::make_shared<Ticket>());
	messages.show("You bought a ticket!");
}
