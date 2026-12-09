#pragma once
#include "worldobject.h"

// A rectangular object that the player cannot walk through.
// Derive from it to make a specific kind of obstacle (Bench, Kiosk, ...)
class Obstacle : public WorldObject
{
public:
	explicit Obstacle(const Box& box);

	bool blocks(float px, float py, float half_size) const override;
	void draw() override;
};
