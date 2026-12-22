#include "victoriascene.h"
#include "bench.h"
#include "servicedoor.h"
#include "validator.h"
#include "exitgates.h"
#include "trackstairs.h"
#include "tracks.h"

VictoriaScene::VictoriaScene(GameContext& context)
	: LocationScene("victoria_bg.png", context)
{
	// Appear on the platform, away from the tracks
	player_start_x = 500.0f;
	player_start_y = 250.0f;
}

void VictoriaScene::buildObjects()
{
	// Every boxFromImage(left, top, right, bottom) is measured in pixels of victoria_bg.png (1280x720)

	// The two benches against the back wall
	add<Bench>(boxFromImage(286.0f, 79.0f, 464.0f, 161.0f));
	add<Bench>(boxFromImage(775.0f, 84.0f, 951.0f, 160.0f));

	// The red service door, in the middle of the back wall
	add<ServiceDoor>(boxFromImage(593.0f, 70.0f, 694.0f, 199.0f));

	// The two validators (EPIKYROSI), left of the exit gates
	add<Validator>(boxFromImage(960.0f, 122.0f, 1005.0f, 178.0f));
	add<Validator>(boxFromImage(951.0f, 367.0f, 1009.0f, 425.0f));

	// The exit gates and the way out (right side): they lead to the story of the run to the AUEB
	add<ExitGates>(boxFromImage(1004.0f, 56.0f, 1280.0f, 476.0f), [this]() { requestScene(SceneId::RunStory); });

	// The barrier and the steps down to the tracks (bottom left), with the danger sign
	// With the key of the homeless man it leads to the story of the tunnels (the easter egg)
	add<TrackStairs>(boxFromImage(6.0f, 411.0f, 130.0f, 521.0f), [this]() { requestScene(SceneId::TunnelStory); });

	// The tracks. The top of the box is the start of the yellow safety strip of the platform
	// (y = 450). The player's feet are about 45 canvas units under the centre that collides, so
	// the player can walk until the feet reach the end of the strip, and never into the tracks.
	add<Tracks>(boxFromImage(0.0f, 450.0f, 1280.0f, 720.0f));
}
