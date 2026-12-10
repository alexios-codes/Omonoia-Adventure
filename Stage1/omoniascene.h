#pragma once
#include "locationscene.h"

// Omonia square: the first location of the game
class OmoniaScene : public LocationScene
{
protected:
	void buildObjects() override;

public:
	OmoniaScene(Wallet& wallet, Inventory& inventory);
};
