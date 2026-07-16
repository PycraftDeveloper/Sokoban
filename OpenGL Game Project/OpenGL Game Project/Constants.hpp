#pragma once
#pragma warning( disable : 4244)

#include <string>

#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
	inline constexpr float N_TILES = 7.0f;

	inline constexpr float NULL_TILE = -1.0f; // 0
	inline constexpr float WALL_TILE = 0.0f / N_TILES; // 1
	inline constexpr float BACKGROUND_TILE = 1.0f / N_TILES; // 2
	inline constexpr float PLAYER_TILE = 2.0f / N_TILES;
	inline constexpr float CRATE_TILE = 3.0f / N_TILES;
	inline constexpr float GOAL_TILE = 4.0f / N_TILES;
	inline constexpr float CRATE_OBJ_MET_TILE = 5.0f / N_TILES;
	inline constexpr float ALBUM_ART_TILE = 6.0f / N_TILES;

	inline constexpr float PI = 3.141592653589793f;
	inline constexpr float TAU = 6.283185307179586f; // tau = 2pi

	inline constexpr float SHAPE_QUALITY = 0.27341772151898736f;

	inline constexpr char BUTTON_IDLE = 0;
	inline constexpr char BUTTON_HOVERED = 1;

	inline static float COLOR_WHITE[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	inline static float COLOR_BLACK[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	inline static float COLOR_TRANS_GRAY[4] = { 0.0f, 0.0f, 0.0f, 0.6f };
	inline static float COLOR_GREEN[4] = { 0.3137f, 0.7843f, 0.4706f, 1.0f };

	inline static char LEVEL_ONE = 0;
	inline static char LEVEL_TWO = 1;
	inline static char LEVEL_THREE = 2;

	inline static char FILE_NULL_TILE = '0';
	inline static char FILE_WALL_TILE = '1';
	inline static char FILE_BACKGROUND_TILE = '2';
	inline static char FILE_PLAYER_TILE = '3';
	inline static char FILE_CRATE_TILE = '4';
	inline static char FILE_GOAL_TILE = '5';
}

#endif