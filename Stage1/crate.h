#pragma once
#include "obstacle.h"

// A cardboard crate lying on the floor of the metro station
class Crate : public Obstacle
{
public:
	explicit Crate(const Box& box) : Obstacle(box) {}
};
