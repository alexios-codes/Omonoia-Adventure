#pragma once
#include "locationscene.h"

// The small hall in front of office GR405, seen from above, where the player arrives through
// the tunnels (the easter egg). There is no maze: only the door of the professor.
class OfficeHallScene : public LocationScene
{
protected:
	void buildObjects() override;
	void onPlayerSpawned() override;

public:
	explicit OfficeHallScene(GameContext& context);
};
