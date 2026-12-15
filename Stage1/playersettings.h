#pragma once
#include "config.h"

// How the player looks and moves in one location. Most locations use the defaults (the values
// of config.h); a location that needs something different (the maze has narrow corridors)
// changes them in its constructor.
struct PlayerSettings
{
	// The sprite is a square of size x size canvas units
	float size = PLAYER_SIZE;

	// Half of the side of the invisible square that collides with the obstacles
	float collision_half_size = PLAYER_COLLISION_HALF_SIZE;

	// false: the player stops the moment it touches an obstacle.
	// true: it slides along the obstacle instead (needed to walk in narrow corridors)
	bool slides_along_walls = false;
};
