#include "mazescene.h"
#include "mazewall.h"
#include "lockeddoor.h"
#include "roomdoor.h"

// maze_bg.png is a grid of 19 x 9 cells. The walls run on the lines of the grid and are 14 pixels
// thick. Everything here is measured in pixels of the picture (1280x720), like the other locations.
static const float GRID_LEFT = 32.0f;      // x of the first vertical line of walls
static const float GRID_TOP = 30.0f;       // y of the first horizontal line of walls
static const float CELL_SIZE = 64.0f;      // distance between two lines
static const float WALL_THICKNESS = 14.0f;

// The player in the maze: the corridors are only about 39 canvas units wide, so the hero is
// much smaller than in the other locations. The collision square is smaller than the sprite,
// so the player can walk close to the walls but never through them.
static const float MAZE_PLAYER_SIZE = 40.0f;
static const float MAZE_PLAYER_COLLISION_HALF_SIZE = 10.0f;

// How much bigger than the picture of a door its clickable box is (pixels of the picture),
// so the door is not too hard to hit with the mouse
static const float DOOR_PADDING = 4.0f;

// A straight piece of wall: it starts at a point of the grid (column, row of the line) and
// goes right (horizontal) or down (vertical) for 'length' cells
struct WallRun
{
	int column;
	int row;
	int length;
	bool horizontal;
};

// All the walls of the maze, taken from the picture (the outer walls included)
static const WallRun WALL_RUNS[] = {
	// Horizontal walls: column, row (of the line), length in cells
	{ 0, 0, 19, true },
	{ 2, 1, 1, true },
	{ 4, 1, 2, true },
	{ 7, 1, 3, true },
	{ 12, 1, 1, true },
	{ 15, 1, 1, true },
	{ 17, 1, 2, true },
	{ 0, 2, 2, true },
	{ 6, 2, 2, true },
	{ 9, 2, 1, true },
	{ 11, 2, 1, true },
	{ 15, 2, 2, true },
	{ 1, 3, 1, true },
	{ 3, 3, 2, true },
	{ 7, 3, 2, true },
	{ 10, 3, 1, true },
	{ 13, 3, 1, true },
	{ 16, 3, 1, true },
	{ 2, 4, 2, true },
	{ 5, 4, 2, true },
	{ 9, 4, 7, true },
	{ 17, 4, 2, true },
	{ 4, 5, 2, true },
	{ 7, 5, 2, true },
	{ 11, 5, 4, true },
	{ 16, 5, 1, true },
	{ 2, 6, 1, true },
	{ 4, 6, 1, true },
	{ 9, 6, 3, true },
	{ 14, 6, 5, true },
	{ 1, 7, 3, true },
	{ 5, 7, 1, true },
	{ 8, 7, 1, true },
	{ 12, 7, 2, true },
	{ 16, 7, 2, true },
	{ 3, 8, 2, true },
	{ 7, 8, 1, true },
	{ 9, 8, 1, true },
	{ 11, 8, 4, true },
	{ 16, 8, 3, true },
	{ 0, 9, 19, true },
	// Vertical walls: column (of the line), row, length in cells
	{ 0, 0, 9, false },
	{ 1, 1, 1, false },
	{ 1, 3, 3, false },
	{ 1, 7, 1, false },
	{ 2, 2, 2, false },
	{ 2, 5, 1, false },
	{ 2, 7, 2, false },
	{ 3, 0, 1, false },
	{ 3, 2, 1, false },
	{ 3, 4, 1, false },
	{ 3, 6, 1, false },
	{ 4, 0, 2, false },
	{ 4, 6, 1, false },
	{ 5, 2, 3, false },
	{ 5, 8, 1, false },
	{ 6, 1, 2, false },
	{ 6, 5, 3, false },
	{ 7, 3, 1, false },
	{ 7, 5, 3, false },
	{ 8, 4, 1, false },
	{ 8, 6, 2, false },
	{ 9, 2, 2, false },
	{ 9, 5, 1, false },
	{ 9, 8, 1, false },
	{ 10, 1, 1, false },
	{ 10, 4, 1, false },
	{ 10, 7, 1, false },
	{ 11, 1, 2, false },
	{ 11, 6, 2, false },
	{ 12, 0, 2, false },
	{ 12, 3, 1, false },
	{ 13, 2, 1, false },
	{ 13, 6, 1, false },
	{ 14, 0, 2, false },
	{ 14, 3, 1, false },
	{ 14, 5, 2, false },
	{ 15, 2, 1, false },
	{ 15, 4, 1, false },
	{ 15, 7, 2, false },
	{ 16, 1, 1, false },
	{ 16, 4, 1, false },
	{ 17, 2, 2, false },
	{ 18, 2, 3, false },
	{ 18, 7, 1, false },
	{ 19, 0, 9, false },
};

MazeScene::MazeScene(GameContext& context)
	: LocationScene("maze_bg.png", context)
{
	// Appear at the entrance of the maze: the cell at the bottom left, where the green
	// "EISODOS" (entrance) sign is
	player_start_x = imageToCanvasX(GRID_LEFT + 0.5f * CELL_SIZE);
	player_start_y = imageToCanvasY(GRID_TOP + 8.5f * CELL_SIZE);

	player_settings.size = MAZE_PLAYER_SIZE;
	player_settings.collision_half_size = MAZE_PLAYER_COLLISION_HALF_SIZE;
	player_settings.slides_along_walls = true;
}

// The box of a door, measured on the picture, a little bigger than the drawing of the door
static Box doorBox(float left, float top, float right, float bottom)
{
	return boxFromImage(left - DOOR_PADDING, top - DOOR_PADDING, right + DOOR_PADDING, bottom + DOOR_PADDING);
}

void MazeScene::buildWalls()
{
	const float half = WALL_THICKNESS / 2.0f;

	for (const WallRun& run : WALL_RUNS)
	{
		// The centre line of the wall, from its first point to its last point
		const float x1 = GRID_LEFT + run.column * CELL_SIZE;
		const float y1 = GRID_TOP + run.row * CELL_SIZE;
		const float x2 = run.horizontal ? x1 + run.length * CELL_SIZE : x1;
		const float y2 = run.horizontal ? y1 : y1 + run.length * CELL_SIZE;

		// ...made thick (the ends too, so that two walls that meet leave no hole)
		add<MazeWall>(boxFromImage(x1 - half, y1 - half, x2 + half, y2 + half));
	}
}

void MazeScene::buildDoors()
{
	// Every box is the drawing of the door in maze_bg.png: left, top, right, bottom.
	// Only the door of room GR405 is the right one; all the others are locked.

	// Top wall
	add<LockedDoor>(doorBox(238.0f, 23.0f, 274.0f, 37.0f), "GR402");
	add<LockedDoor>(doorBox(814.0f, 23.0f, 850.0f, 37.0f), "A513");
	add<LockedDoor>(doorBox(1199.0f, 24.0f, 1233.0f, 36.0f), "GR509");

	// Left wall
	add<LockedDoor>(doorBox(25.0f, 109.0f, 39.0f, 144.0f), "GR501");

	// Right wall
	add<LockedDoor>(doorBox(1241.0f, 300.0f, 1255.0f, 336.0f), "GR417");

	// Bottom wall
	add<LockedDoor>(doorBox(302.0f, 599.0f, 338.0f, 613.0f), "A516");
	// The right door: it leads to the office of professor GP
	add<RoomDoor>(doorBox(622.0f, 599.0f, 658.0f, 613.0f), "GR405", [this]() { requestScene(SceneId::OfficeStory); });
	add<LockedDoor>(doorBox(942.0f, 599.0f, 978.0f, 613.0f), "A412");
}

void MazeScene::buildObjects()
{
	buildWalls();
	buildDoors();
}
