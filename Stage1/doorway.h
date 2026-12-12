#pragma once
#include "clickableobstacle.h"

// An entrance or an exit: a clickable obstacle whose on_use function takes the player
// somewhere else (another location, for example).
class Doorway : public ClickableObstacle
{
public:
	using ClickableObstacle::ClickableObstacle;
};
