#include "trackstairs.h"
#include "player.h"
#include "tunnelkey.h"

void TrackStairs::use(Player& player)
{
	if (!player.getInventory().has<TunnelKey>())
	{
		player.getMessages().show("The barrier is locked. There is a small keyhole...");
		return;
	}

	Doorway::use(player);
}
