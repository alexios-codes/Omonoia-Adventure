#pragma once
#include "doorway.h"

// An exit of the metro station: leads back to the square
class MetroExit : public Doorway
{
public:
	MetroExit(const Box& box, std::function<void()> go_to_square)
		: Doorway(box, std::move(go_to_square))
	{
	}
};
