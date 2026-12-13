#include "victoriascene.h"

VictoriaScene::VictoriaScene(GameContext& context)
	: LocationScene("victoria_bg.png", context)
{
	// Appear on the platform, away from the tracks
	player_start_x = 500.0f;
	player_start_y = 250.0f;
}

void VictoriaScene::buildObjects()
{
	// No objects yet: the collision boxes of this station will be added later
}
