#pragma once
#include "obstacle.h"

// The exit of the platform, as one block: the gates with the white turnstile units, the green
// arrows and the way out (EXODOS) with its escalators
class ExitGates : public Obstacle
{
public:
	explicit ExitGates(const Box& box) : Obstacle(box) {}
};
