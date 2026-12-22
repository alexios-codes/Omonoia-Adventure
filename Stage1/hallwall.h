#pragma once
#include "obstacle.h"

// A piece of wall of the hall in front of office GR405
class HallWall : public Obstacle
{
public:
	explicit HallWall(const Box& box) : Obstacle(box) {}
};
