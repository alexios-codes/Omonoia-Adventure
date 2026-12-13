#pragma once
#include "locationscene.h"

// Victoria metro station platform: the third location of the game.
// The player arrives here from the gates of the Omonia metro station, with a ticket.
class VictoriaScene : public LocationScene
{
protected:
	void buildObjects() override;

public:
	VictoriaScene(GameContext& context);
};
