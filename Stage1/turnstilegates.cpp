#include "turnstilegates.h"
#include "player.h"
#include "ticket.h"

void TurnstileGates::use(Player& player)
{
	if (!player.getInventory().has<Ticket>())
	{
		player.getMessages().show("You need a ticket!");
		return;
	}

	ClickableObstacle::use(player);
}
