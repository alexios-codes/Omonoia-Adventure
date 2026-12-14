#pragma once
#include "doorway.h"

// The steps that go down from the platform to the tracks, closed by a barrier,
// together with the red DANGER sign above them. This is the hidden (easter egg) exit of the
// platform. It is a Doorway, so it glows like every other exit when the player is close and the
// mouse is over it. A click calls on_use, which the location will give it later; until then it
// does nothing.
class TrackStairs : public Doorway
{
public:
	explicit TrackStairs(const Box& box, std::function<void()> on_use = nullptr)
		: Doorway(box, std::move(on_use))
	{
	}
};
