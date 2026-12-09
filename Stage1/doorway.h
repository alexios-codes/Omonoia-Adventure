#pragma once
#include "obstacle.h"
#include <functional>

// An entrance or an exit: an obstacle the player cannot walk through, but can click on to
// go somewhere else (another location, for example).
// When the player is close to it AND the mouse is over it, a white border glows around it.
// A left click at that moment calls the on_use function.
class Doorway : public Obstacle
{
	std::function<void()> on_use;

public:
	Doorway(const Box& box, std::function<void()> on_use);

	void interact(float player_x, float player_y) override;
};
