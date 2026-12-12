#pragma once
#include "ellipseobstacle.h"

// The round dark green lid on the floor (a circle)
class Manhole : public EllipseObstacle
{
public:
	explicit Manhole(const Box& box) : EllipseObstacle(box) {}
};
