#pragma once
#include "obstacle.h"

// The yellow wet floor sign
class WetFloorSign : public Obstacle
{
public:
	explicit WetFloorSign(const Box& box) : Obstacle(box) {}
};
