#include "doorway.h"

Doorway::Doorway(const Box& box, std::function<void()> on_use)
	: Obstacle(box), on_use(std::move(on_use))
{
}

void Doorway::interact(float player_x, float player_y)
{
	// updateHighlight() makes the doorway glow and tells if it was clicked
	if (updateHighlight(player_x, player_y) && on_use)
		on_use();
}
