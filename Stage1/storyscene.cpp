#include "storyscene.h"
#include "config.h"
#include "graphics.h"
#include <string>

StoryScene::StoryScene(const std::string& slide_prefix, int slide_count, SceneId next_scene)
	: slide_prefix(slide_prefix), slide_count(slide_count), next_scene(next_scene)
{
}

void StoryScene::init()
{
	// <prefix>1.png ... <prefix>N.png, each one covers the whole canvas
	for (int i = 1; i <= slide_count; i++)
	{
		slides.push_back(std::make_unique<StaticImage>(slide_prefix + std::to_string(i) + ".png",
			CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT));
		slides.back()->init();
	}
}

void StoryScene::enter()
{
	// The story always starts from the first slide
	current_slide = 0;
}

void StoryScene::update(float dt)
{
	graphics::MouseState mouse;
	graphics::getMouseState(mouse);

	if (!mouse.button_left_pressed)
		return;

	if (current_slide + 1 < slides.size())
	{
		// Next slide
		current_slide++;
	}
	else
	{
		// After the last slide the story is over and the next scene starts
		requestScene(next_scene);
	}
}

void StoryScene::draw()
{
	if (current_slide < slides.size())
		slides[current_slide]->draw();
}
