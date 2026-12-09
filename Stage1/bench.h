#pragma once
#include "obstacle.h"

// A bench of the square
class Bench : public Obstacle
{
public:
	explicit Bench(const Box& box) : Obstacle(box) {}
};
