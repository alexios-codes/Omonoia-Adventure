#pragma once
#include "locationscene.h"

// Omonia metro station: the second location of the game
class MetroScene : public LocationScene
{
protected:
	void buildObjects() override;

public:
	MetroScene(Wallet& wallet, Inventory& inventory);
};
