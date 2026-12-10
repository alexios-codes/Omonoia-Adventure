#include "game.h"
#include "titlescene.h"
#include "storyscene.h"
#include "omoniascene.h"
#include "metroscene.h"
#include "config.h"
#include "graphics.h"

void Game::init()
{
	scenes[SceneId::Title] = std::make_unique<TitleScene>();
	scenes[SceneId::Story] = std::make_unique<StoryScene>();
	scenes[SceneId::Omonia] = std::make_unique<OmoniaScene>(wallet, inventory);
	scenes[SceneId::Metro] = std::make_unique<MetroScene>(wallet, inventory);

	for (auto& entry : scenes)
		entry.second->init();

	coin_counter.init();
	inventory_screen.init();

	// The game starts from the title screen
	changeScene(SceneId::Title);
}

void Game::changeScene(SceneId next)
{
	auto it = scenes.find(next);
	if (it == scenes.end())
		return;

	current_scene = next;
	it->second->enter();
}

void Game::updateFade(float dt)
{
	fade_time += dt;
	if (fade_time < FADE_DURATION_MS)
		return;

	fade_time = 0.0f;
	if (fade == Fade::Out)
	{
		// The screen is completely black: switch the scene and start showing it
		changeScene(pending_scene);
		pending_scene = SceneId::None;
		fade = Fade::In;
	}
	else
	{
		fade = Fade::None;
	}
}

void Game::updateInventoryKey()
{
	// The key is "held down" for many frames: react only on the frame it goes down
	const bool i_is_down = graphics::getKeyState(graphics::SCANCODE_I);
	const bool just_pressed = i_is_down && !i_was_down;
	i_was_down = i_is_down;

	if (!just_pressed)
		return;

	// The inventory exists only inside the locations, and not in the middle of a scene change
	auto it = scenes.find(current_scene);
	if (fade != Fade::None || it == scenes.end() || !it->second->usesInventory())
		return;

	inventory_screen.toggle();
}

void Game::update(float dt)
{
	updateInventoryKey();

	// While fading out the scene is frozen, so the player cannot do anything else
	if (fade == Fade::Out)
	{
		updateFade(dt);
		return;
	}

	auto it = scenes.find(current_scene);
	if (it == scenes.end())
		return;

	// The game is paused while the inventory is open
	if (inventory_screen.isOpen())
		return;

	it->second->update(dt);

	if (fade == Fade::In)
		updateFade(dt);

	// Start fading if the active scene asked for another one
	const SceneId next = it->second->takeRequestedScene();
	if (next != SceneId::None && scenes.count(next) > 0)
	{
		pending_scene = next;
		fade = Fade::Out;
		fade_time = 0.0f;
	}
}

void Game::drawFade() const
{
	if (fade == Fade::None)
		return;

	// Opacity of the black cover: 0 -> 1 while fading out, 1 -> 0 while fading in
	float amount = fade_time / FADE_DURATION_MS;
	if (amount > 1.0f)
		amount = 1.0f;
	const float opacity = (fade == Fade::Out) ? amount : 1.0f - amount;

	graphics::Brush cover;
	cover.fill_color[0] = 0.0f;
	cover.fill_color[1] = 0.0f;
	cover.fill_color[2] = 0.0f;
	cover.fill_opacity = opacity;
	cover.outline_opacity = 0.0f;
	graphics::drawRect(CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT, cover);
}

void Game::draw()
{
	auto it = scenes.find(current_scene);
	if (it != scenes.end())
		it->second->draw();

	// The inventory window, if it is open, covers the game
	inventory_screen.draw();

	// The fade covers the game, but not the coin counter
	drawFade();

	// The coin counter is always visible, over everything else
	coin_counter.draw();
}
