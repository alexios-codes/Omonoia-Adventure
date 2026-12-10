#pragma once
#include "gameobject.h"
#include "inventory.h"

// The window of the inventory: a dark cover over the game and a panel with the slots of the
// inventory. It is opened and closed with the "i" key (see Game). It only shows the
// inventory, it never changes it.
class InventoryScreen : public GameObject
{
	const Inventory& inventory;
	bool open = false;

public:
	explicit InventoryScreen(const Inventory& inventory);

	bool isOpen() const { return open; }
	void toggle() { open = !open; }
	void close() { open = false; }

	void init() override;
	void update(float dt) override;
	void draw() override;   // draws nothing while it is closed
};