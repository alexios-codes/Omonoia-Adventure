#include "game.h"
#include "titlescene.h"
#include "storyscene.h"
#include "omoniascene.h"
#include "metroscene.h"
#include "victoriascene.h"
#include "mazescene.h"
#include "quizscene.h"
#include "officehallscene.h"
#include "questions.h"
#include "config.h"
#include "graphics.h"

void Game::createScenes()
{
	scenes.clear();

	scenes[SceneId::Title] = std::make_unique<TitleScene>();
	scenes[SceneId::Story] = std::make_unique<StoryScene>("story_slide_", STORY_SLIDE_COUNT, SceneId::Omonia);
	scenes[SceneId::Omonia] = std::make_unique<OmoniaScene>(context);
	scenes[SceneId::Metro] = std::make_unique<MetroScene>(context);
	scenes[SceneId::Victoria] = std::make_unique<VictoriaScene>(context);
	scenes[SceneId::RunStory] = std::make_unique<StoryScene>("run_slide_", RUN_STORY_SLIDE_COUNT, SceneId::Maze);
	scenes[SceneId::Maze] = std::make_unique<MazeScene>(context);

	// The easter egg: the story in the tunnels, which ends right in front of office GR405
	scenes[SceneId::TunnelStory] = std::make_unique<StoryScene>("tunnel_slide_", TUNNEL_STORY_SLIDE_COUNT, SceneId::OfficeHall);
	scenes[SceneId::OfficeHall] = std::make_unique<OfficeHallScene>(context);
	// Through the tunnels he is not late: the professor accepts the project without questions
	scenes[SceneId::EarlyOfficeStory] = std::make_unique<StoryScene>("early_office_slide_", EARLY_OFFICE_STORY_SLIDE_COUNT, SceneId::GameWon);

	// The office of professor GP: the dialogue, the questions and the two possible endings
	scenes[SceneId::OfficeStory] = std::make_unique<StoryScene>("office_slide_", OFFICE_STORY_SLIDE_COUNT, SceneId::Quiz);
	scenes[SceneId::Quiz] = std::make_unique<QuizScene>(cppTheoryQuestions(), QUIZ_PASS_SCORE, SceneId::GameWon, SceneId::GameOver);
	scenes[SceneId::GameOver] = std::make_unique<StoryScene>("game_over_", 1, SceneId::Title);
	scenes[SceneId::GameWon] = std::make_unique<StoryScene>("game_won_", 1, SceneId::Title);

	for (auto& entry : scenes)
		entry.second->init();
}

void Game::startNewGame()
{
	wallet = Wallet{ START_COINS };
	inventory = Inventory{};
	homeless_man_screen.reset();
	message_board.init();
	createScenes();
}

void Game::init()
{
	createScenes();

	coin_counter.init();
	message_board.init();
	inventory_screen.init();
	kiosk_screen.init();
	ticket_machine_screen.init();
	homeless_man_screen.init();

	overlays[OverlayId::Inventory] = &inventory_screen;
	overlays[OverlayId::Kiosk] = &kiosk_screen;
	overlays[OverlayId::TicketMachine] = &ticket_machine_screen;
	overlays[OverlayId::HomelessMan] = &homeless_man_screen;

	// The game starts from the title screen
	changeScene(SceneId::Title);
}

void Game::changeScene(SceneId next)
{
	// Coming back to the title screen from the end of the game: a new game starts from scratch
	if (next == SceneId::Title && current_scene != SceneId::Title)
		startNewGame();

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

bool Game::inGameplay() const
{
	const auto it = scenes.find(current_scene);
	return it != scenes.end() && it->second->isGameplay();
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
	if (fade != Fade::None || !inGameplay())
		return;

	// Another window (the kiosk) is open: the inventory cannot be opened over it
	const Overlay* active = activeOverlay();
	if (active && active != &inventory_screen)
		return;

	inventory_screen.toggle();
}

Overlay* Game::activeOverlay() const
{
	for (const auto& entry : overlays)
		if (entry.second->isOpen())
			return entry.second;
	return nullptr;
}

void Game::openRequestedOverlay(Scene& scene)
{
	const auto it = overlays.find(scene.takeRequestedOverlay());
	if (it != overlays.end())
		it->second->show();
}

void Game::update(float dt)
{
	// Messages fade away with time, even while the game is paused or fading
	message_board.update(dt);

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

	// The game is paused while a window (inventory, kiosk) is open: only that window is updated
	if (Overlay* overlay = activeOverlay())
	{
		overlay->update(dt);
		return;
	}

	it->second->update(dt);

	// The scene may ask for a window to open over it (e.g. the kiosk)
	openRequestedOverlay(*it->second);

	if (fade == Fade::In)
		updateFade(dt);

	// Start fading if the active scene asked for another one
	const SceneId next = it->second->takeRequestedScene();
	if (next != SceneId::None && scenes.count(next) > 0)
	{
		fade_keeps_counter = it->second->isGameplay() && scenes.at(next)->isGameplay();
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

	// The counter exists only while the game is played, not in the title and the story.
	// It is drawn under the fade when the game starts, so it appears together with the scene
	const bool show_counter = inGameplay();
	const bool counter_over_fade = (fade == Fade::None) || fade_keeps_counter;
	if (show_counter && !counter_over_fade)
		coin_counter.draw();

	// The windows (inventory, kiosk), if one is open, cover the game
	for (const auto& entry : overlays)
		entry.second->draw();

	// Messages ("The bottle has been washed!") are shown over the windows
	if (show_counter)
		message_board.draw();

	drawFade();

	// Between two game scenes the counter stays visible during the fade
	if (show_counter && counter_over_fade)
		coin_counter.draw();
}