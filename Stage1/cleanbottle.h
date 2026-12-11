#pragma once
#include "item.h"

// The bottle after it was washed in the fountain
class CleanBottle : public Item
{
public:
	CleanBottle() : Item("Clean bottle", "bottle_clean.png") {}
};
