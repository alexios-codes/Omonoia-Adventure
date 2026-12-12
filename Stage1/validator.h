#pragma once
#include "obstacle.h"

// A ticket validation post (EPIKYROSI) next to the gates
class Validator : public Obstacle
{
public:
	explicit Validator(const Box& box) : Obstacle(box) {}
};
