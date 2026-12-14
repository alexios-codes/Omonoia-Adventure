#pragma once
#include "locationscene.h"

// The maze of corridors inside the AUEB building: the fourth location of the game.
// The player arrives here after the story of the run from Victoria square.
class MazeScene : public LocationScene
{
protected:
	void buildObjects() override;

public:
	MazeScene(GameContext& context);
};
