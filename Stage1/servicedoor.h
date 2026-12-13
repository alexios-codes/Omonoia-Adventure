#pragma once
#include "obstacle.h"

// The red service door of the platform, under the "PLATFORMS" sign
class ServiceDoor : public Obstacle
{
public:
	explicit ServiceDoor(const Box& box) : Obstacle(box) {}
};
