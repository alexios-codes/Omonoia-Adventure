#include "mazescene.h"

MazeScene::MazeScene(GameContext& context)
	: LocationScene("maze_bg.png", context)
{
	// Appear at the entrance of the maze (bottom of the picture), measured in pixels of maze_bg.png
	player_start_x = imageToCanvasX(576.0f);
	player_start_y = imageToCanvasY(600.0f);
}

void MazeScene::buildObjects()
{
	// Nothing yet: the walls, the doors and the other objects of the maze will be added here
	// (with add<...>(boxFromImage(...))), measured in pixels of maze_bg.png (1280x720)
}
