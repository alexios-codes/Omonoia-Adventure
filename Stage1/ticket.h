#pragma once
#include "item.h"

// A metro ticket, bought from a ticket machine. The gates let the player through with it.
class Ticket : public Item
{
public:
	Ticket() : Item("Ticket", "ticket.png") {}
};
