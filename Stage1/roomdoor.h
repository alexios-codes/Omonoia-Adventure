#pragma once
#include "classroomdoor.h"

// The door of the classroom the player is looking for (GR405). It is a normal clickable door:
// what happens when it is clicked is decided by the on_use function the scene gives it.
// The maze gives it the function that takes the player into the office of the professor.
class RoomDoor : public ClassroomDoor
{
public:
	using ClassroomDoor::ClassroomDoor;
};
