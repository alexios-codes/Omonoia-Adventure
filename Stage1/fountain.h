#pragma once
#include "ellipseobstacle.h"

// The pool in the centre of the fountain
class Fountain : public EllipseObstacle
{
public:
	explicit Fountain(const Box& box) : EllipseObstacle(box) {}
};
