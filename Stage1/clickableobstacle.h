#pragma once
#include "obstacle.h"
#include <functional>

// An obstacle the player cannot walk through, but can click on to make something happen
// (go to another location, open a window...).
// When the player is close to it AND the mouse is over it, a white border glows around it.
// A left click at that moment stops the player and calls the on_use function.
// Derive from it to give the object a name and a meaning (Doorway, Kiosk, ...).
// A derived class can change what happens on a click by overriding use().
class ClickableObstacle : public Obstacle
{
	std::function<void()> on_use;

protected:
	// Called when the object was clicked while the player is close to it. By default it calls
	// on_use. A derived class can override it to check something first (coins, a ticket...)
	// and then call this version, or to refuse and show a message.
	virtual void use(Player& player);

public:
	ClickableObstacle(const Box& box, std::function<void()> on_use);

	void interact(Player& player) override;
};
