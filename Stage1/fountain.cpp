#include "fountain.h"
#include "player.h"

void Fountain::interact(Player& player)
{
	Inventory& inventory = player.getInventory();

	// The first item of the inventory that can be washed
	int slot_to_wash = -1;
	for (int slot = 0; slot < inventory.size() && slot_to_wash < 0; slot++)
	{
		const std::shared_ptr<Item> item = inventory.get(slot);
		if (item && item->canBeWashed())
			slot_to_wash = slot;
	}

	// updateHighlight() computes the glow and tells if the fountain was clicked
	const bool clicked = updateHighlight(player.getX(), player.getY());

	// Nothing to wash: the fountain does not glow and a click does nothing
	if (slot_to_wash < 0)
	{
		highlighted = false;
		return;
	}

	if (!clicked)
		return;

	// The item is replaced, in the same slot, by its clean version, and the player is told
	const std::shared_ptr<Item> dirty = inventory.get(slot_to_wash);
	const std::shared_ptr<Item> clean = dirty->washed();
	if (!clean)
		return;

	inventory.set(slot_to_wash, clean);
	player.getMessages().show(dirty->washMessage());
}