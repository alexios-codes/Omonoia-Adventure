#pragma once
#include "worldobject.h"

// The bottle that lies on a bench. It is not an obstacle (the bench below it is),
// so it only reacts to the player: when the player is close and the mouse is over it,
// it glows. Picking it up will be added later.
class Bottle : public WorldObject
{
public:
	explicit Bottle(const Box& box) : WorldObject(box) {}

	void interact(float player_x, float player_y) override
	{
		updateHighlight(player_x, player_y);
	}
};
