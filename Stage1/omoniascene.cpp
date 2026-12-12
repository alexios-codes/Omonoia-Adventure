#include "omoniascene.h"
#include "kiosk.h"
#include "bench.h"
#include "fountain.h"
#include "bottle.h"
#include "metroentrance.h"

OmoniaScene::OmoniaScene(GameContext& context)
	: LocationScene("omonia_bg.png", context)
{
}

void OmoniaScene::onPlayerSpawned()
{
	context.messages.show("I need to get out of here...");
}

void OmoniaScene::buildObjects()
{
	// Every boxFromImage(left, top, right, bottom) is measured in pixels of omonia_bg.png (1280x720)

	// Clicking on the kiosk (when close) opens its sell window
	add<Kiosk>(boxFromImage(379.0f, 9.0f, 501.0f, 101.0f), [this]() { requestOverlay(OverlayId::Kiosk); });

	// Benches: top, bottom left, bottom right
	add<Bench>(boxFromImage(768.0f, 21.0f, 912.0f, 61.0f));
	add<Bench>(boxFromImage(388.0f, 567.0f, 532.0f, 607.0f));
	add<Bench>(boxFromImage(748.0f, 567.0f, 892.0f, 607.0f));

	// Only the pool of water and the edge of its rim (centre 640, 320 - radius 90).
	// The wide stone ring around the pool is flat, so the player can walk on it.
	add<Fountain>(boxFromImage(550.0f, 230.0f, 730.0f, 410.0f));

	// The bottle on the bottom left bench (added after the bench, so its glow is drawn over it)
	// (the second box is the piece of bench that covers the bottle after it is picked up)
	add<Bottle>(boxFromImage(478.0f, 574.0f, 528.0f, 598.0f), boxFromImage(474.0f, 572.0f, 534.0f, 608.0f));

	// Both metro entrances lead to the metro station
	auto go_to_metro = [this]() { requestScene(SceneId::Metro); };

	// Left and right entrance
	add<MetroEntrance>(boxFromImage(19.0f, 224.0f, 213.0f, 416.0f), go_to_metro);
	add<MetroEntrance>(boxFromImage(1067.0f, 224.0f, 1261.0f, 416.0f), go_to_metro);
}