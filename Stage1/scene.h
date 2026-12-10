#pragma once
#include "gameobject.h"

// Identifies every scene (screen) of the game
enum class SceneId
{
	None,
	Title,
	Story,
	Omonia,
	Metro
};

// A scene is one "screen" of the game: the title screen, the story, a location...
// Only one scene is active at a time. A scene asks the game to switch to
// another one by calling requestScene().
class Scene : public GameObject
{
	SceneId requested = SceneId::None;

protected:
	void requestScene(SceneId next) { requested = next; }

public:
	// Called every time the scene becomes the active one
	virtual void enter() {}

	// True if the player can open the inventory ("i" key) while this scene is active
	virtual bool usesInventory() const { return false; }

	// Used by the Game: returns the scene that was asked for (or None) and clears the request
	SceneId takeRequestedScene()
	{
		const SceneId next = requested;
		requested = SceneId::None;
		return next;
	}
};
