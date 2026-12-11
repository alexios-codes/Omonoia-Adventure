#pragma once
#include "ellipseobstacle.h"

// The pool in the centre of the fountain. When the player carries something that can be
// washed (the dirty bottle), the pool glows when the player is close and the mouse is over it;
// a click washes the item in the inventory.
class Fountain : public EllipseObstacle
{
public:
	explicit Fountain(const Box& box) : EllipseObstacle(box) {}

	void interact(Player& player) override;
};