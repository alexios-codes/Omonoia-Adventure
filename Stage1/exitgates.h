#pragma once
#include "doorway.h"

// The exit of the platform, as one block: the gates with the white turnstile units, the green
// arrows and the way out (EXODOS) with its escalators.
// It is a Doorway, so it glows (like every other exit) when the player is close and the mouse is
// over it. A click calls on_exit, which the location gives it (if it is empty, a click does nothing).
class ExitGates : public Doorway
{
public:
	explicit ExitGates(const Box& box, std::function<void()> on_exit = nullptr)
		: Doorway(box, std::move(on_exit))
	{
	}
};
