#include "metroscene.h"
#include "metroexit.h"
#include "ticketmachine.h"
#include "crate.h"
#include "validator.h"
#include "turnstilegates.h"
#include "beggar.h"
#include "wetfloorsign.h"
#include "manhole.h"

MetroScene::MetroScene(GameContext& context)
	: LocationScene("metro_bg.png", context)
{
	// Appear on the open floor in the middle of the station
	player_start_x = 500.0f;
	player_start_y = 250.0f;
}

void MetroScene::buildObjects()
{
	// Every boxFromImage(left, top, right, bottom) is measured in pixels of metro_bg.png (1280x720)

	// Both exits lead back to Omonia square
	auto go_to_omonia = [this]() { requestScene(SceneId::Omonia); };

	// Left and right exit (the escalators)
	add<MetroExit>(boxFromImage(0.0f, 220.0f, 175.0f, 465.0f), go_to_omonia);
	add<MetroExit>(boxFromImage(1115.0f, 228.0f, 1280.0f, 467.0f), go_to_omonia);

	// The three ticket machines (clicking on one, with enough coins, opens the window to buy a ticket)
	auto open_ticket_machine = [this]() { requestOverlay(OverlayId::TicketMachine); };
	add<TicketMachine>(boxFromImage(521.0f, 88.0f, 599.0f, 173.0f), open_ticket_machine);
	add<TicketMachine>(boxFromImage(604.0f, 88.0f, 679.0f, 175.0f), open_ticket_machine);
	add<TicketMachine>(boxFromImage(684.0f, 88.0f, 761.0f, 178.0f), open_ticket_machine);

	// The two crates
	add<Crate>(boxFromImage(266.0f, 165.0f, 339.0f, 241.0f));
	add<Crate>(boxFromImage(945.0f, 167.0f, 1018.0f, 236.0f));

	// The two validators, left and right of the gates
	add<Validator>(boxFromImage(375.0f, 355.0f, 421.0f, 410.0f));
	add<Validator>(boxFromImage(819.0f, 358.0f, 864.0f, 408.0f));

	// The turnstiles and the escalators to the trains: with a ticket they lead to Victoria station
	add<TurnstileGates>(boxFromImage(411.0f, 390.0f, 828.0f, 628.0f), [this]() { requestScene(SceneId::Victoria); });

	// The man sitting on the floor (bottom left): clicking on him (when close) opens his window
	add<Beggar>(boxFromImage(191.0f, 509.0f, 399.0f, 627.0f), [this]() { requestOverlay(OverlayId::HomelessMan); });

	// The wet floor sign and the round lid (right side)
	add<WetFloorSign>(boxFromImage(891.0f, 463.0f, 941.0f, 525.0f));
	add<Manhole>(boxFromImage(1011.0f, 506.0f, 1063.0f, 558.0f));
}
