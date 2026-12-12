#include "clickableobstacle.h"
#include "player.h"

ClickableObstacle::ClickableObstacle(const Box& box, std::function<void()> on_use)
	: Obstacle(box), on_use(std::move(on_use))
{
}

void ClickableObstacle::interact(Player& player)
{
	// updateHighlight() makes the object glow and tells if it was clicked
	if (updateHighlight(player.getX(), player.getY()) && on_use)
	{
		// The click that used the object must not also make the player walk
		player.stopMoving();
		on_use();
	}
}
