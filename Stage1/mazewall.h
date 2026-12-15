#pragma once
#include "obstacle.h"

// A piece of wall of the maze: a long thin rectangle that the player cannot cross
class MazeWall : public Obstacle
{
public:
	explicit MazeWall(const Box& box) : Obstacle(box) {}
};
