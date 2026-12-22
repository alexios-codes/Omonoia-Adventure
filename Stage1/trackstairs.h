#pragma once
#include "doorway.h"

// The steps that go down from the platform to the tracks, closed by a barrier,
// together with the red DANGER sign above them. This is the hidden (easter egg) exit of the
// platform. It is a Doorway, so it glows like every other exit when the player is close and the
// mouse is over it. The barrier is locked: a click calls on_use only if the player carries the
// TunnelKey, otherwise a message says that it is locked.
class TrackStairs : public Doorway
{
protected:
	void use(Player& player) override;

public:
	explicit TrackStairs(const Box& box, std::function<void()> on_use = nullptr)
		: Doorway(box, std::move(on_use))
	{
	}
};
