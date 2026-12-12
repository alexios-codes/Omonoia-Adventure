#pragma once
#include "clickableobstacle.h"

// The turnstiles and the escalators to the trains, as one block. Clicking on it (when close)
// without a ticket only shows a message; with a ticket it calls on_pass (the way to the trains,
// which the location will give it later).
class TurnstileGates : public ClickableObstacle
{
protected:
	void use(Player& player) override;

public:
	explicit TurnstileGates(const Box& box, std::function<void()> on_pass = nullptr)
		: ClickableObstacle(box, std::move(on_pass))
	{
	}
};
