#pragma once

// The coins of the player. They are not part of the Inventory (the slots): they are only
// a number, shown in the top right corner of the screen.
// There is one wallet for the whole game (it belongs to the Game), so the coins stay
// the same when the player moves from one location to another.
class Wallet
{
	int coins;

public:
	explicit Wallet(int start_coins = 0) : coins(start_coins) {}

	int getCoins() const { return coins; }

	// The player gets coins (a reward, a sale, ...). Zero or negative amounts are ignored
	void receiveCoins(int amount)
	{
		if (amount > 0)
			coins += amount;
	}

	bool canAfford(int amount) const { return amount >= 0 && amount <= coins; }

	// The player pays. Returns true and takes the coins only if there are enough of them
	bool spendCoins(int amount)
	{
		if (!canAfford(amount))
			return false;

		coins -= amount;
		return true;
	}
};
