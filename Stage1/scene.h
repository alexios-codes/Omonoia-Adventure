#pragma once
#include "gameobject.h"
#include "overlay.h"

// Identifies every scene (screen) of the game
enum class SceneId
{
	None,
	Title,
	Story,
	Omonia,
	Metro,
	Victoria,
	RunStory,
	Maze,
	OfficeStory,
	TunnelStory,
	OfficeHall,
	EarlyOfficeStory,
	Quiz,
	GameOver,
	GameWon
};

// A scene is one "screen" of the game: the title screen, the story, a location...
// Only one scene is active at a time. A scene asks the game to switch to
// another one by calling requestScene().
class Scene : public GameObject
{
	SceneId requested = SceneId::None;
	OverlayId requested_overlay = OverlayId::None;

protected:
	void requestScene(SceneId next) { requested = next; }

	// Asks the game to open a window (overlay) over this scene
	void requestOverlay(OverlayId overlay) { requested_overlay = overlay; }

public:
	// Called every time the scene becomes the active one
	virtual void enter() {}

	// True for the scenes where the game is played (the locations): they show the coin counter
	// and the player can open the inventory ("i" key). False for the title and the story.
	virtual bool isGameplay() const { return false; }

	// Used by the Game: returns the scene that was asked for (or None) and clears the request
	SceneId takeRequestedScene()
	{
		const SceneId next = requested;
		requested = SceneId::None;
		return next;
	}

	// Used by the Game: returns the overlay that was asked for (or None) and clears the request
	OverlayId takeRequestedOverlay()
	{
		const OverlayId overlay = requested_overlay;
		requested_overlay = OverlayId::None;
		return overlay;
	}
};