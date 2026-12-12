#pragma once
#include "obstacle.h"

// A ticket machine of the metro station
class TicketMachine : public Obstacle
{
public:
	explicit TicketMachine(const Box& box) : Obstacle(box) {}
};
