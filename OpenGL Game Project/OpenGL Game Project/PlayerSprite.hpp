#pragma once

#include "Sprite.hpp"

class PlayerSprite : public Sprite {
public:
	PlayerSprite() {
		SetTileID(Constants::PLAYER_TILE);
	}

	void Compute();
};