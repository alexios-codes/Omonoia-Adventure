#include "locationscene.h"
#include "config.h"
#include "graphics.h"

LocationScene::LocationScene(const std::string& background_texture, Wallet& wallet, Inventory& inventory)
	: wallet(wallet), inventory(inventory)
{
	// The background fills the whole canvas
	background = std::make_unique<StaticImage>(background_texture,
		CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT);
}

void LocationScene::init()
{
	background->init();

	buildObjects();
	for (auto& object : objects)
		object->init();
}

void LocationScene::enter()
{
	// When coming back to a location, the player must not continue an old walk
	if (player)
		player->stopMoving();
}

void LocationScene::update(float dt)
{
	// The player is created only once, after a short delay since the program started
	if (!player && graphics::getGlobalTime() > PLAYER_SPAWN_DELAY_MS)
	{
		player = std::make_unique<Player>(objects, wallet, inventory, player_start_x, player_start_y);
		player->init();
	}

	if (player)
	{
		player->update(dt);

		// Let the objects react to the player (glow, doors, ...)
		for (auto& object : objects)
			object->interact(player->getX(), player->getY());
	}
}

void LocationScene::draw()
{
	background->draw();

	for (auto& object : objects)
		object->draw();

	if (player)
		player->draw();
}
