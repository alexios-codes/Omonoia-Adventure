#pragma once
#include "scene.h"
#include "staticimage.h"
#include <memory>
#include <vector>

// The story slides. A left click shows the next slide, and after the last one
// the first location starts.
class StoryScene : public Scene
{
	std::vector<std::unique_ptr<StaticImage>> slides;
	size_t current_slide = 0;

public:
	void init() override;
	void enter() override;
	void update(float dt) override;
	void draw() override;
};
