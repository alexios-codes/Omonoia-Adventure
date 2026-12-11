#include "bottle.h"
#include "player.h"
#include "dirtybottle.h"

Bottle::Bottle(const Box& box, const Box& patch_box)
	: WorldObject(box),
	bench_patch(std::make_unique<StaticImage>("bench_patch.png",
		patch_box.x, patch_box.y, patch_box.width, patch_box.height))
{
}

void Bottle::interact(Player& player)
{
	if (picked_up)
		return;

	// updateHighlight() makes the bottle glow and tells if it was clicked
	if (updateHighlight(player.getX(), player.getY()))
	{
		// If the inventory is full the bottle stays where it is
		if (player.getInventory().add(std::make_shared<DirtyBottle>()))
		{
			picked_up = true;
			highlighted = false;
		}
	}
}

void Bottle::draw()
{
	if (picked_up)
		bench_patch->draw();
	else
		WorldObject::draw();   // the glow, if the bottle is highlighted
}