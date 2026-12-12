#pragma once
#include "item.h"
#include "config.h"

// The bottle after it was washed in the fountain. The kiosk buys it.
class CleanBottle : public Item
{
public:
	CleanBottle() : Item("Clean bottle", "bottle_clean.png") {}

	int getSellPrice() const override { return CLEAN_BOTTLE_PRICE; }
};
