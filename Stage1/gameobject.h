#pragma once

// Abstract base class of everything that is updated and drawn in the game
// (scenes, the player, obstacles, static images, ...).
// The game engine only talks to objects through this interface, so any new
// kind of object can be added just by deriving from it.
class GameObject
{
public:
	virtual ~GameObject() = default;

	// Called once, before the object is used
	virtual void init() = 0;

	// Called every frame. dt is the frame time in milliseconds
	virtual void update(float dt) = 0;

	// Called every frame, after update
	virtual void draw() = 0;
};
