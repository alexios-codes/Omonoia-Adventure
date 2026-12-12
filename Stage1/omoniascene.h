#pragma once
#include "locationscene.h"

// Omonia square: the first location of the game
class OmoniaScene : public LocationScene
{
protected:
	void buildObjects() override;

	// The player thinks about leaving, as soon as he appears (after the story slides)
	void onPlayerSpawned() override;

public:
	OmoniaScene(GameContext& context);
};
