#pragma once
#include "classroomdoor.h"

// A door of a wrong classroom: it never opens. Clicking it shows that it is locked, and the
// player mumbles something to himself (a different sentence each time).
class LockedDoor : public ClassroomDoor
{
protected:
	void use(Player& player) override;

public:
	LockedDoor(const Box& box, const std::string& room)
		: ClassroomDoor(box, room)
	{
	}
};
