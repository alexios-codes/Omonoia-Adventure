#pragma once
#include "gameobject.h"
#include "worldobject.h"
#include "gamecontext.h"
#include "config.h"
#include "playersettings.h"
#include <string>

// The hero of the game. It walks to the point the user clicks with the mouse
// and stops when it would hit an obstacle.
class Player : public GameObject
{
	// The objects of the current location (owned by the scene, not by the player)
	const ObjectList& objects;

	// What the player has and sees (shared by the whole game, see Game)
	GameContext& context;

	// The size of the player and how it collides in this location
	PlayerSettings settings;

	// Current position in the canvas
	// Where the player appears in the location
	float start_x;
	float start_y;

	float pos_x;
	float pos_y;

	// The point the user selected with the left click
	float target_x;
	float target_y;

	// Speed in canvas units per millisecond
	static constexpr float move_speed = 0.2f;

	// Time passed since the last change of walking frame (ms)
	float animation_time = 0.0f;

	// Current frame: 0, 1, 2, 3 correspond to the files _1, _2, _3, _4
	int animation_frame = 0;

	// True while the player walks towards the target
	bool is_moving = false;

	// Name of the current direction, used to build the PNG file name
	std::string direction = "down";

	bool collides(float next_x, float next_y) const;
	void readMouseTarget();
	void updateDirection(float dx, float dy);
	void moveTowardsTarget(float dx, float dy, float distance, float dt);
	bool slideAlongWall(float dx, float dy, float movement);
	void updateAnimation(float dt);
	void clampToCanvas();
	std::string currentTexture() const;

public:
	Player(const ObjectList& objects, GameContext& context, float start_x, float start_y,
		const PlayerSettings& settings = PlayerSettings());

	// Cancels the current walk: the player stands still where it is
	void stopMoving();

	Wallet& getWallet() { return context.wallet; }
	Inventory& getInventory() { return context.inventory; }
	MessageBoard& getMessages() { return context.messages; }

	float getX() const { return pos_x; }
	float getY() const { return pos_y; }

	void init() override;
	void update(float dt) override;
	void draw() override;
};
