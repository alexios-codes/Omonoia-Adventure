#pragma once
#include "obstacle.h"

// The man sitting on the floor with his things
class Beggar : public Obstacle
{
public:
	explicit Beggar(const Box& box) : Obstacle(box) {}
};
