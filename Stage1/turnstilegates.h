#pragma once
#include "obstacle.h"

// The row of turnstiles with the two escalators to the trains, as one block
class TurnstileGates : public Obstacle
{
public:
	explicit TurnstileGates(const Box& box) : Obstacle(box) {}
};
