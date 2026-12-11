#include "doorway.h"
#include "player.h"

Doorway::Doorway(const Box& box, std::function<void()> on_use)
	: Obstacle(box), on_use(std::move(on_use))
{
}

void Doorway::interact(Player& player)
{
	// updateHighlight() makes the doorway glow and tells if it was clicked
	if (updateHighlight(player.getX(), player.getY()) && on_use)
		on_use();
}