#pragma once
#include "wallet.h"
#include "inventory.h"
#include "messageboard.h"

// Everything the player has or sees that is shared by the WHOLE game, whatever the location:
// the coins, the inventory and the messages. It is owned by the Game; the locations and the
// player only keep a reference to it. Adding a new shared thing here does not change
// the constructors of the scenes.
struct GameContext
{
	Wallet& wallet;
	Inventory& inventory;
	MessageBoard& messages;
};
