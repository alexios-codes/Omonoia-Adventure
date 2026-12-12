#pragma once
#include "gameobject.h"

// Identifies every overlay of the game
enum class OverlayId
{
	None,
	Inventory,
	Kiosk,
	TicketMachine,
	HomelessMan
};

// A window drawn over the game: the inventory, the window of the kiosk...
// While an overlay is open the Game pauses the location under it, so the mouse and the
// keyboard are used only by the overlay. A closed overlay draws nothing.
// A new window only has to derive from this class and be registered in the Game.
class Overlay : public GameObject
{
	bool open = false;

protected:
	// Called when the overlay opens / closes, so it can prepare itself
	virtual void onShow() {}
	virtual void onHide() {}

public:
	bool isOpen() const { return open; }

	void show()
	{
		if (open)
			return;
		open = true;
		onShow();
	}

	void hide()
	{
		if (!open)
			return;
		open = false;
		onHide();
	}

	void toggle()
	{
		if (open)
			hide();
		else
			show();
	}
};
