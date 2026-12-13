#pragma once
#include "obstacle.h"

// The rails and the track bed below the platform: the player must never walk into them.
// It is a wide obstacle along the platform edge, so the train side of the station is closed
// to the player whatever else is placed on the platform.
class Tracks : public Obstacle
{
public:
	explicit Tracks(const Box& box) : Obstacle(box) {}
};
