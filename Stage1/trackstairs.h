#pragma once
#include "obstacle.h"

// The steps that go down from the platform to the tracks, closed by a barrier,
// together with the red DANGER sign above them
class TrackStairs : public Obstacle
{
public:
	explicit TrackStairs(const Box& box) : Obstacle(box) {}
};
