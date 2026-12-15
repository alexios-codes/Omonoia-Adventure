#pragma once
#include "gameobject.h"
#include "box.h"
#include <memory>
#include <vector>
#include "graphics.h"

class Player;

// Base class of everything that is placed inside a location: benches, the kiosk, the
// fountain, entrances, items lying around...
// It is a rectangle on the canvas. By default an object can be walked through, does nothing
// and is invisible (it is part of the background picture); derived classes change that:
//   - blocks()    says if the player can walk through it
//   - interact()  lets it react to the player and the mouse
class WorldObject : public GameObject
{
protected:
	float x;        // centre
	float y;
	float width;
	float height;

	// True while the player is close to the object AND the mouse is over it: it glows
	bool highlighted = false;

	// Half of the side of the collision square of the player in this location (the location
	// tells it to the object when it adds it)
	float player_half_size = PLAYER_COLLISION_HALF_SIZE;

	// How close the player must be (to the area it is not allowed to enter) to use the object.
	// A derived class can change it.
	virtual float interactRange() const { return INTERACT_RANGE; }

	// True if the point is inside the shape of the object, made bigger by margin
	virtual bool contains(float px, float py, float margin) const;

	// Updates 'highlighted' from the position of the player and of the mouse.
	// Returns true if the object was also clicked with the left mouse button.
	bool updateHighlight(float player_x, float player_y);

	// White border around the object
	virtual void drawGlow() const;

	// The look of one layer of the glow (0 is the sharp outline, the next ones are fainter)
	static const int GLOW_LAYERS = 4;
	graphics::Brush glowBrush(int layer) const;

public:
	explicit WorldObject(const Box& box);

	void setPlayerHalfSize(float half_size) { player_half_size = half_size; }

	// True if a player whose centre is at (px, py) and whose collision square has the
	// given half size cannot be there because of this object
	virtual bool blocks(float px, float py, float half_size) const;

	// Called every frame, after the player moved. The object can look at the player
	// (position, inventory, coins...) and react
	virtual void interact(Player& player);

	void init() override;
	void update(float dt) override;
	void draw() override;
};

// The objects of one location. unique_ptr is used so that all kinds of objects can live in
// the same container and are deleted automatically.
using ObjectList = std::vector<std::unique_ptr<WorldObject>>;