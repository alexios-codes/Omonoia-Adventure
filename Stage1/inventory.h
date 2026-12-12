#pragma once
#include "config.h"
#include "item.h"
#include <array>
#include <memory>

// The things the player carries: a fixed number of slots (INVENTORY_SLOTS), each one is
// empty or holds one item. The coins are NOT here, they are in the Wallet.
// There is one inventory for the whole game (it belongs to the Game).
class Inventory
{
	std::array<std::shared_ptr<Item>, INVENTORY_SLOTS> slots;

	bool isValidSlot(int slot) const { return slot >= 0 && slot < INVENTORY_SLOTS; }

public:
	int size() const { return INVENTORY_SLOTS; }

	// The item of a slot, or nullptr if the slot is empty (or does not exist)
	std::shared_ptr<Item> get(int slot) const
	{
		return isValidSlot(slot) ? slots[slot] : nullptr;
	}

	int count() const
	{
		int used = 0;
		for (const auto& slot : slots)
			if (slot)
				used++;
		return used;
	}

	bool isFull() const { return count() == INVENTORY_SLOTS; }

	// True if at least one slot holds an item of type T (or derived from T), e.g. has<Ticket>()
	template <class T>
	bool has() const
	{
		for (const auto& slot : slots)
			if (std::dynamic_pointer_cast<const T>(slot))
				return true;
		return false;
	}

	// Puts the item in the first empty slot. Returns false (and changes nothing)
	// if there is no empty slot
	bool add(std::shared_ptr<Item> item)
	{
		if (!item)
			return false;

		for (auto& slot : slots)
		{
			if (!slot)
			{
				slot = std::move(item);
				return true;
			}
		}
		return false;
	}

	// Puts the item in a given slot, replacing what was there (nothing happens if the slot does not exist)
	void set(int slot, std::shared_ptr<Item> item)
	{
		if (isValidSlot(slot))
			slots[slot] = std::move(item);
	}

	// Takes the item out of a slot and returns it (nullptr if the slot was empty)
	std::shared_ptr<Item> remove(int slot)
	{
		if (!isValidSlot(slot))
			return nullptr;

		std::shared_ptr<Item> item = slots[slot];
		slots[slot] = nullptr;
		return item;
	}
};