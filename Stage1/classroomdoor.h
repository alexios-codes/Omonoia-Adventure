#pragma once
#include "doorway.h"
#include <string>

// The door of a classroom, in the outer wall of the maze (every one has a sign with its name,
// like GR405). It glows when the player is in the corridor in front of it and the mouse is over
// it. What happens on a click depends on the kind of door: LockedDoor, RoomDoor.
class ClassroomDoor : public Doorway
{
	std::string room;

	// A door can be used only from the corridor right in front of it, not from the next one
	// behind a wall (the corridors are narrow, so the usual INTERACT_RANGE would be too much)
	static constexpr float DOOR_INTERACT_RANGE = 25.0f;

protected:
	float interactRange() const override { return DOOR_INTERACT_RANGE; }

	const std::string& getRoom() const { return room; }

public:
	ClassroomDoor(const Box& box, const std::string& room, std::function<void()> on_use = nullptr)
		: Doorway(box, std::move(on_use)), room(room)
	{
	}
};
