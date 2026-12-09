#pragma once
#include "scene.h"
#include <map>
#include <memory>

// The engine of the game. It owns all the scenes, keeps track of the active
// one and switches between them when a scene asks for it.
class Game
{
	std::map<SceneId, std::unique_ptr<Scene>> scenes;
	SceneId current_scene = SceneId::Title;

	// A scene change is done in two halves: the screen fades to black (Out),
	// the scene is switched while it is black, and then it fades back in (In)
	enum class Fade { None, Out, In };
	Fade fade = Fade::None;
	float fade_time = 0.0f;                  // ms passed in the current half
	SceneId pending_scene = SceneId::None;   // the scene we are fading to

	void changeScene(SceneId next);
	void updateFade(float dt);
	void drawFade() const;

public:
	void init();
	void update(float dt);
	void draw();
};
