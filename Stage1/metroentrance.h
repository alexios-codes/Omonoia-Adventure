#pragma once
#include "doorway.h"

// An entrance to the metro station
class MetroEntrance : public Doorway
{
public:
	MetroEntrance(const Box& box, std::function<void()> go_to_metro)
		: Doorway(box, std::move(go_to_metro))
	{
	}
};
