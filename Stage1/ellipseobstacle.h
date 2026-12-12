#pragma once
#include "obstacle.h"

// A round obstacle: the ellipse that fits inside the given box
// (a circle when the box is a square)
class EllipseObstacle : public Obstacle
{
	float radius_x;
	float radius_y;

protected:
	bool contains(float px, float py, float margin) const override;
	void drawGlow() const override;
	void drawDebugBox() const override;

public:
	explicit EllipseObstacle(const Box& box);

	bool blocks(float px, float py, float half_size) const override;
	void draw() override;
};