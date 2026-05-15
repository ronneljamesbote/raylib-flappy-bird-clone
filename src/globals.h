#pragma once

#define BASE_SIZE(multipler) float multipler * 32;

namespace Constants {
// Screen settings
inline constexpr int SCREEN_WIDTH = 1280;
inline constexpr int SCREEN_HEIGHT = 720;
inline constexpr int GAME_WIDTH = 640;
inline constexpr int GAME_HEIGHT = 360;

// Pillar and obstacle settings
inline constexpr int PILLARS_WIDTH = BASE_SIZE((1.3));
inline constexpr int PILLARS_INITIAL_X = BASE_SIZE((7));
inline constexpr int PILLARS_HORIZONTAL_GAP = BASE_SIZE((4));
inline constexpr int PILLARS_VERTICAL_GAP = BASE_SIZE((4));
inline constexpr int PILLARS_MIN_HEIGHT = BASE_SIZE((2));
inline constexpr int PILLARS_MAX_HEIGHT = GAME_HEIGHT - PILLARS_VERTICAL_GAP;

// Physics settings
inline constexpr float PILLARS_SPEED = 0.50f;
inline constexpr float GRAVITY_FORCE = 1.2f;
inline constexpr float JUMP_FORCE = 20.0f;
inline constexpr float DELTATIME_MULTIPLIER = 120.0f;

// Game settings
inline constexpr bool DEBUG_ENABLED = false;
inline constexpr int MAX_OBSTACLES = 10;
} // namespace Constants
