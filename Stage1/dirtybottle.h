#pragma once
#include "item.h"
#include "cleanbottle.h"

// The bottle that was lying on the bench. The fountain can wash it.
class DirtyBottle : public Item
{
public:
	DirtyBottle() : Item("Dirty bottle", "bottle_dirty.png") {}

	bool canBeWashed() const override { return true; }

	std::shared_ptr<Item> washed() const override { return std::make_shared<CleanBottle>(); }

	std::string washMessage() const override { return "The bottle has been washed!"; }

	std::string getKioskReaction() const override { return "What's that!? I only buy clean bottles!"; }

	std::string getKioskThought() const override { return "I need to find a way to clean this bottle"; }
};
