#pragma once
#include "obstacle.h"
#include <functional>

// An obstacle the player cannot walk through, but can click on to make something happen
// (go to another location, open a window...).
// When the player is close to it AND the mouse is over it, a white border glows around it.
// A left click at that moment stops the player and calls the on_use function.
// Derive from it to give the object a name and a meaning (Doorway, Kiosk, ...).
class ClickableObstacle : public Obstacle
{
	std::function<void()> on_use;

public:
	ClickableObstacle(const Box& box, std::function<void()> on_use);

	void interact(Player& player) override;
};
