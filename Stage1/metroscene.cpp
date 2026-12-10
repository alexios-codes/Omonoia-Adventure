#include "metroscene.h"
#include "doorway.h"

MetroScene::MetroScene(Wallet& wallet, Inventory& inventory)
	: LocationScene("metro_bg.png", wallet, inventory)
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

	// Left and right exit
	add<Doorway>(boxFromImage(0.0f, 248.0f, 152.0f, 442.0f), go_to_omonia);
	add<Doorway>(boxFromImage(1128.0f, 248.0f, 1280.0f, 442.0f), go_to_omonia);

	// More objects (ticket machines, gates, ...) will be added here
}
