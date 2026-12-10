#include "player.h"
#include "config.h"
#include "graphics.h"
#include <cmath>

Player::Player(const ObjectList& objects, Wallet& wallet, Inventory& inventory, float start_x, float start_y)
	: objects(objects), wallet(wallet), inventory(inventory), start_x(start_x), start_y(start_y),
	pos_x(start_x), pos_y(start_y), target_x(start_x), target_y(start_y)
{
}

void Player::init()
{
	// Put the player at the starting point, standing still
	pos_x = target_x = start_x;
	pos_y = target_y = start_y;
	animation_time = 0.0f;
	animation_frame = 0;
	is_moving = false;
	direction = "down";
}

bool Player::collides(float next_x, float next_y) const
{
	for (const auto& object : objects)
	{
		if (object->blocks(next_x, next_y, PLAYER_COLLISION_HALF_SIZE))
			return true;
	}
	return false;
}

void Player::readMouseTarget()
{
	graphics::MouseState mouse;
	graphics::getMouseState(mouse);

	// A new target is chosen only when the left button is pressed.
	// The mouse position is converted from window to canvas coordinates
	if (mouse.button_left_pressed)
	{
		target_x = graphics::windowToCanvasX(mouse.cur_pos_x);
		target_y = graphics::windowToCanvasY(mouse.cur_pos_y);
	}
}

void Player::updateDirection(float dx, float dy)
{
	// Absolute values are used so that the signs do not matter when
	// comparing horizontal and vertical movement
	const float abs_dx = std::fabs(dx);
	const float abs_dy = std::fabs(dy);

	// A diagonal direction is chosen only when both axes move significantly.
	// 0.4142 is tan(22.5 degrees).
	const bool is_diagonal = abs_dx > abs_dy * 0.4142f && abs_dy > abs_dx * 0.4142f;

	if (is_diagonal)
	{
		if (dx < 0.0f && dy < 0.0f)
			direction = "upleft";
		else if (dx > 0.0f && dy < 0.0f)
			direction = "upright";
		else if (dx < 0.0f && dy > 0.0f)
			direction = "downleft";
		else
			direction = "downright";
	}
	else if (abs_dx > abs_dy)
	{
		direction = dx > 0.0f ? "right" : "left";
	}
	else
	{
		direction = dy > 0.0f ? "down" : "up";
	}
}

void Player::stopMoving()
{
	target_x = pos_x;
	target_y = pos_y;
	is_moving = false;
}

void Player::moveTowardsTarget(float dx, float dy, float distance, float dt)
{
	// How far the player can go in this frame (dt makes it independent of the FPS)
	const float movement = move_speed * dt;

	// If the target is reached in this frame, stand exactly on it so we never overshoot.
	// Otherwise move along the normalized direction vector.
	float next_x = target_x;
	float next_y = target_y;
	if (distance > movement)
	{
		next_x = pos_x + dx / distance * movement;
		next_y = pos_y + dy / distance * movement;
	}

	if (collides(next_x, next_y))
	{
		// Hitting an obstacle stops the movement immediately
		stopMoving();
	}
	else
	{
		pos_x = next_x;
		pos_y = next_y;
	}
}

void Player::updateAnimation(float dt)
{
	if (is_moving)
	{
		// Next walking frame every 120 ms, cycling through 0, 1, 2, 3
		animation_time += dt;
		if (animation_time >= 120.0f)
		{
			animation_time = 0.0f;
			animation_frame = (animation_frame + 1) % 4;
		}
	}
	else
	{
		// Standing still: back to the idle picture
		animation_time = 0.0f;
		animation_frame = 0;
	}
}

void Player::clampToCanvas()
{
	if (pos_x < 0) pos_x = 0;
	if (pos_y < 0) pos_y = 0;
	if (pos_x > CANVAS_WIDTH) pos_x = CANVAS_WIDTH;
	if (pos_y > CANVAS_HIGHT) pos_y = CANVAS_HIGHT;
}

void Player::update(float dt)
{
	readMouseTarget();

	const float dx = target_x - pos_x;
	const float dy = target_y - pos_y;
	const float distance = std::sqrt(dx * dx + dy * dy);

	// The player is moving as long as there is distance left to the target
	is_moving = distance > 0.0f;
	if (is_moving)
	{
		updateDirection(dx, dy);
		moveTowardsTarget(dx, dy, distance, dt);
	}

	updateAnimation(dt);
	clampToCanvas();
}

std::string Player::currentTexture() const
{
	if (is_moving)
		return assetPath("player_walk_" + direction + "_" + std::to_string(animation_frame + 1) + ".png");

	return assetPath("player_idle.png");
}

void Player::draw()
{
	graphics::Brush br;
	br.outline_opacity = 0.0f;
	br.texture = currentTexture();

	// The sprite is centred on the position of the player
	graphics::drawRect(pos_x, pos_y, PLAYER_SIZE, PLAYER_SIZE, br);
}
