#pragma once
#include "obstacle.h"

// The kiosk (periptero)
class Kiosk : public Obstacle
{
public:
	explicit Kiosk(const Box& box) : Obstacle(box) {}
};
