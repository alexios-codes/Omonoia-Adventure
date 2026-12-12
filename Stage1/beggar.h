#pragma once
#include "clickableobstacle.h"

// The homeless man sitting on the floor of the metro station.
// Clicking on him (when close) calls on_use, which opens his window.
class Beggar : public ClickableObstacle
{
public:
	Beggar(const Box& box, std::function<void()> on_use)
		: ClickableObstacle(box, std::move(on_use))
	{
	}
};
