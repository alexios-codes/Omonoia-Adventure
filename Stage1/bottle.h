#pragma once
#include "worldobject.h"
#include "staticimage.h"
#include <memory>

// The bottle that lies on a bench. It is not an obstacle (the bench below it is).
// When the player is close and the mouse is over it, it glows; a click puts a DirtyBottle
// in the inventory of the player (if there is a free slot).
class Bottle : public WorldObject
{
	bool picked_up = false;

	// The bottle is part of the background picture, so it cannot be removed from it.
	// After the pick up, this piece of bench (taken from the identical bench next to it)
	// is drawn over the bottle.
	std::unique_ptr<StaticImage> bench_patch;

public:
	// box: where the bottle is - patch_box: the area of the bench that covers it
	Bottle(const Box& box, const Box& patch_box);

	void interact(Player& player) override;
	void draw() override;
};