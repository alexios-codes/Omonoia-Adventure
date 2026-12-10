#pragma once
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
};