#pragma once
#include "clickableobstacle.h"

// The kiosk (periptero). The player cannot walk through it; clicking on it (when close)
// calls on_use, which the location uses to open the sell window of the kiosk.
class Kiosk : public ClickableObstacle
{
public:
	Kiosk(const Box& box, std::function<void()> on_use)
		: ClickableObstacle(box, std::move(on_use))
	{
	}
};
