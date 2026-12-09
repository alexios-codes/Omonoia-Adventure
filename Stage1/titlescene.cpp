#include "titlescene.h"
#include "config.h"
#include "graphics.h"

void TitleScene::init()
{
	// Title picture over the whole canvas
	images.push_back(std::make_unique<StaticImage>("title_screen.png",
		CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT));

	// "Press any key" button at the bottom centre of the screen
	images.push_back(std::make_unique<StaticImage>("press_any_key.png",
		CANVAS_WIDTH / 2.0f, CANVAS_HIGHT - 130.0f, 800.0f, 260.0f, false));

	for (auto& image : images)
		image->init();
}

void TitleScene::update(float dt)
{
	// Check all the keys that SGG knows about
	for (int key = graphics::SCANCODE_UNKNOWN; key < graphics::NUM_SCANCODES; key++)
	{
		if (graphics::getKeyState(static_cast<graphics::scancode_t>(key)))
		{
			// Any key starts the story
			requestScene(SceneId::Story);
			return;
		}
	}
}

void TitleScene::draw()
{
	for (auto& image : images)
		image->draw();
}
