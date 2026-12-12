#pragma once
#include "clickableobstacle.h"

// A ticket machine of the metro station. Clicking on it (when close) opens its window,
// but only if the player has enough coins for a ticket: otherwise a message tells the price.
class TicketMachine : public ClickableObstacle
{
protected:
	void use(Player& player) override;

public:
	TicketMachine(const Box& box, std::function<void()> on_use)
		: ClickableObstacle(box, std::move(on_use))
	{
	}
};
