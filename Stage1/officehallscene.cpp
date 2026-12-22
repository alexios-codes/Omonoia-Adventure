#include "officehallscene.h"
#include "hallwall.h"
#include "roomdoor.h"

// Every number is measured in pixels of office_hall_bg.png (1280x720)

OfficeHallScene::OfficeHallScene(GameContext& context)
	: LocationScene("office_hall_bg.png", context)
{
	// Appear at the bottom of the hall, in front of the door
	player_start_x = imageToCanvasX(640.0f);
	player_start_y = imageToCanvasY(560.0f);
}

void OfficeHallScene::buildObjects()
{
	// The back wall, at the top of the picture
	add<HallWall>(boxFromImage(0.0f, 0.0f, BG_IMAGE_WIDTH, 150.0f));

	// The door of office GR405. The player is on time here, so the story is a different one
	add<RoomDoor>(boxFromImage(588.0f, 32.0f, 692.0f, 152.0f), "GR405",
		[this]() { requestScene(SceneId::EarlyOfficeStory); });
}

void OfficeHallScene::onPlayerSpawned()
{
	context.messages.show("Office GR405... right here!");
}
