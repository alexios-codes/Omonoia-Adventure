#pragma once
#include "gameobject.h"
#include "config.h"
#include <string>

// The short messages shown to the player ("The bottle has been washed!", ...).
// One message at a time is shown in a small panel at the bottom of the screen; it fades in,
// stays for a while and fades out. A new message replaces the current one.
// There is one board for the whole game (it belongs to the Game), so a message stays
// visible even if the player changes location.
class MessageBoard : public GameObject
{
	std::string text;
	float duration = 0.0f;   // how long the current message stays, in ms
	float elapsed = 0.0f;    // ms since the current message appeared
	bool showing = false;

public:
	void show(const std::string& message, float duration_ms = MESSAGE_DURATION_MS);

	bool isShowing() const { return showing; }

	void init() override;
	void update(float dt) override;
	void draw() override;   // draws nothing when there is no message

};
