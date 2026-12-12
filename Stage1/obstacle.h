#pragma once
#include "worldobject.h"

// A rectangular object that the player cannot walk through.
// Derive from it to make a specific kind of obstacle (Bench, Kiosk, ...)
class Obstacle : public WorldObject
{
protected:
	// Debug only: red outline of the object's own rectangle (not grown by the player's size)
	virtual void drawDebugBox() const;

public:
	explicit Obstacle(const Box& box);

	bool blocks(float px, float py, float half_size) const override;
	void draw() override;
};
