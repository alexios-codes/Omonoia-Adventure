#pragma once
#include "gameobject.h"
#include "wallet.h"

// The coin counter of the screen: a coin and the number of coins of the player,
// in the top right corner. It is always visible (the Game draws it over everything).
// It only shows the wallet, it never changes it.
class CoinCounter : public GameObject
{
	const Wallet& wallet;

public:
	explicit CoinCounter(const Wallet& wallet);

	void init() override;
	void update(float dt) override;
	void draw() override;
};
