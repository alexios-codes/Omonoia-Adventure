#pragma once
#include "scene.h"
#include "wallet.h"
#include "inventory.h"
#include "gamecontext.h"
#include "coincounter.h"
#include "inventoryscreen.h"
#include "kioskscreen.h"
#include "ticketmachinescreen.h"
#include "homelessmanscreen.h"
#include "messageboard.h"
#include "overlay.h"
#include "config.h"
#include <map>
#include <memory>

// The engine of the game. It owns all the scenes, keeps track of the active
// one and switches between them when a scene asks for it.
class Game
{
	std::map<SceneId, std::unique_ptr<Scene>> scenes;
	SceneId current_scene = SceneId::Title;

	// What the player has. It is here, and not in a location, so it is the same everywhere.
	// The coins are not in the inventory: the wallet is separate.
	Wallet wallet{ START_COINS };
	Inventory inventory;
	MessageBoard message_board;

	// All of the above, handed to the scenes and the player
	GameContext context{ wallet, inventory, message_board };

	// What is shown over every scene
	CoinCounter coin_counter{ wallet };           // always visible, top right
	InventoryScreen inventory_screen{ inventory };   // visible only after pressing "i"
	KioskScreen kiosk_screen{ wallet, inventory, message_board };   // opened by clicking on the kiosk
	TicketMachineScreen ticket_machine_screen{ wallet, inventory, message_board };   // opened by clicking on a ticket machine
	HomelessManScreen homeless_man_screen{ wallet, inventory, message_board };   // opened by clicking on the homeless man
	bool i_was_down = false;                      // to react once per press of the "i" key

	// The windows drawn over the game. While one is open the scene below is paused.
	std::map<OverlayId, Overlay*> overlays;

	// True during a fade between two game scenes: then the counter stays over the fade.
	// When the game starts or ends, the counter fades together with the scene.
	bool fade_keeps_counter = false;

	// A scene change is done in two halves: the screen fades to black (Out),
	// the scene is switched while it is black, and then it fades back in (In)
	enum class Fade { None, Out, In };
	Fade fade = Fade::None;
	float fade_time = 0.0f;                  // ms passed in the current half
	SceneId pending_scene = SceneId::None;   // the scene we are fading to

	// Creates all the scenes (from scratch) and initialises them
	void createScenes();

	// Everything starts again: the coins, the inventory and every scene
	void startNewGame();

	void changeScene(SceneId next);
	void updateInventoryKey();
	Overlay* activeOverlay() const;   // the open overlay, or nullptr
	void openRequestedOverlay(Scene& scene);
	bool inGameplay() const;   // is the active scene one where the game is played?
	void updateFade(float dt);
	void drawFade() const;

public:
	void init();
	void update(float dt);
	void draw();
};