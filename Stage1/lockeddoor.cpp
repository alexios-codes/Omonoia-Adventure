#include "lockeddoor.h"
#include "player.h"
#include <random>

// What the player mumbles after finding a locked door
static const char* const MUMBLES[] = {
	"Damn, not this door...",
	"Wrong door again...",
	"Ugh, not this one either.",
	"Seriously? Another wrong door!",
	"Not this one... think, think...",
	"Of course it's locked...",
	"Where on earth is GR405?!",
	"Great. Another wasted minute."
};

static const int MUMBLE_COUNT = static_cast<int>(sizeof(MUMBLES) / sizeof(MUMBLES[0]));

// A random sentence, never the same one twice in a row
static std::string randomMumble()
{
	static std::mt19937 engine{ std::random_device{}() };
	static int last = -1;

	int index = std::uniform_int_distribution<int>(0, MUMBLE_COUNT - 1)(engine);
	if (index == last)
		index = (index + 1) % MUMBLE_COUNT;

	last = index;
	return MUMBLES[index];
}

void LockedDoor::use(Player& player)
{
	// The door does not open, so ClassroomDoor::use (the on_use function) is not called
	player.getMessages().show("This door is locked. \"" + randomMumble() + "\"");
}
