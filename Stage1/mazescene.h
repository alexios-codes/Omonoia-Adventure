#pragma once
#include "locationscene.h"

// The maze of corridors inside the AUEB building: the fourth location of the game.
// The player arrives here after the story of the run from Victoria square. The player has to
// find the door of room GR405; all the other doors are locked.
class MazeScene : public LocationScene
{
	// The walls of the maze and the doors of the classrooms
	void buildWalls();
	void buildDoors();

protected:
	void buildObjects() override;

public:
	MazeScene(GameContext& context);
};
