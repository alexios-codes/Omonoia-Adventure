#pragma once
#include "classroomdoor.h"

// The door of the classroom the player is looking for (GR405). It is a normal clickable door:
// what happens when it is clicked is decided by the on_use function the scene gives it.
// For now the scene gives none, so clicking it does nothing yet.
class RoomDoor : public ClassroomDoor
{
public:
	using ClassroomDoor::ClassroomDoor;
};
