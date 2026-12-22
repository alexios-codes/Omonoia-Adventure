#pragma once
#include "item.h"

// The old key of the metro tunnels, a present of the homeless man. It opens the barrier
// of the steps that go down to the tracks in Victoria station (see TrackStairs).
class TunnelKey : public Item
{
public:
	TunnelKey() : Item("Tunnel key", "tunnel_key.png") {}
};
