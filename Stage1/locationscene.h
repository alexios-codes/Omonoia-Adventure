#pragma once
#include "scene.h"
#include "staticimage.h"
#include "worldobject.h"
#include "player.h"
#include "wallet.h"
#include "inventory.h"
#include <memory>
#include <string>
#include <utility>

// Base class of every place of the game where the player walks around.
// It owns the background, the objects and the player. A concrete location
// only has to say which background it uses and which objects it has.
class LocationScene : public Scene
{
protected:
	std::unique_ptr<StaticImage> background;

	// The coins and the inventory of the player (owned by Game, shared by all the locations)
	Wallet& wallet;
	Inventory& inventory;

	// Declared before the player: the player keeps a reference to this list,
	// so it must be destroyed first
	ObjectList objects;
	std::unique_ptr<Player> player;

	// Where the player appears. A location can change it in its constructor.
	float player_start_x = PLAYER_START_X;
	float player_start_y = PLAYER_START_Y;

	// Creates all the objects of this location (with add<...>())
	virtual void buildObjects() = 0;

	// Creates an object of type T (Bench, Kiosk, ...), puts it in the location and returns it.
	// The arguments are the ones of the constructor of T.
	template <class T, class... Args>
	T& add(Args&&... args)
	{
		auto object = std::make_unique<T>(std::forward<Args>(args)...);
		T& reference = *object;
		objects.push_back(std::move(object));
		return reference;
	}

	LocationScene(const std::string& background_texture, Wallet& wallet, Inventory& inventory);

public:
	void init() override;
	void enter() override;
	bool usesInventory() const override { return true; }
	void update(float dt) override;
	void draw() override;
};
