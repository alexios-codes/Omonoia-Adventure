#pragma once
#include "overlay.h"
#include "inventory.h"

// The window of the inventory: a dark cover over the game and a panel with the slots of the
// inventory. It is opened and closed with the "i" key (see Game). It only shows the
// inventory, it never changes it.
// (isOpen / show / hide / toggle come from Overlay.)
class InventoryScreen : public Overlay
{
	const Inventory& inventory;

public:
	explicit InventoryScreen(const Inventory& inventory);

	void init() override;
	void update(float dt) override;
	void draw() override;   // draws nothing while it is closed
};