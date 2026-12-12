#include "ticketmachine.h"
#include "player.h"
#include "config.h"
#include <string>

void TicketMachine::use(Player& player)
{
	if (!player.getWallet().canAfford(TICKET_PRICE))
	{
		player.getMessages().show("Ticket costs " + std::to_string(TICKET_PRICE) + " coins");
		return;
	}

	ClickableObstacle::use(player);
}
