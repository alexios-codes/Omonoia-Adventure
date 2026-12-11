#pragma once
#include <memory>
#include <string>

// Something the player can carry in the inventory.
// Derive from it to make specific items (a key, a bottle, ...) with their own behaviour.
class Item
{
	std::string name;
	std::string icon;   // file name of the picture shown in the slot (inside the assets folder)

public:
	Item(std::string name, std::string icon)
		: name(std::move(name)), icon(std::move(icon))
	{
	}

	virtual ~Item() = default;

	const std::string& getName() const { return name; }
	const std::string& getIcon() const { return icon; }

	// True if the item gets clean when the player uses it on the fountain
	virtual bool canBeWashed() const { return false; }

	// The clean version of the item (only for items that can be washed)
	virtual std::shared_ptr<Item> washed() const { return nullptr; }
};