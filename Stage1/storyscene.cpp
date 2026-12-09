#include "storyscene.h"
#include "config.h"
#include "graphics.h"
#include <string>

void StoryScene::init()
{
	// story_slide_1.png ... story_slide_N.png, each one covers the whole canvas
	for (int i = 1; i <= STORY_SLIDE_COUNT; i++)
	{
		slides.push_back(std::make_unique<StaticImage>("story_slide_" + std::to_string(i) + ".png",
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
		// After the last slide the real game starts
		requestScene(SceneId::Omonia);
	}
}

void StoryScene::draw()
{
	if (current_slide < slides.size())
		slides[current_slide]->draw();
}
