#pragma once
#include "scene.h"
#include "staticimage.h"
#include <memory>
#include <string>
#include <vector>

// A story told with slides. A left click shows the next slide, and after the last one
// the scene that was given in the constructor starts.
// The same class tells every story of the game: each one has its own pictures
// (slide_prefix + N + ".png") and its own next scene.
class StoryScene : public Scene
{
	std::vector<std::unique_ptr<StaticImage>> slides;
	size_t current_slide = 0;

	std::string slide_prefix;   // e.g. "story_slide_"
	int slide_count;
	SceneId next_scene;         // where the game goes after the last slide

public:
	StoryScene(const std::string& slide_prefix, int slide_count, SceneId next_scene);

	void init() override;
	void enter() override;
	void update(float dt) override;
	void draw() override;
};
