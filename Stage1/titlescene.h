#pragma once
#include "scene.h"
#include "staticimage.h"
#include <memory>
#include <vector>

// The first screen. Any key starts the story.
class TitleScene : public Scene
{
	std::vector<std::unique_ptr<StaticImage>> images;

public:
	void init() override;
	void update(float dt) override;
	void draw() override;
};
