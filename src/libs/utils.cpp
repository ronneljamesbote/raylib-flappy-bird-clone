#include "globals.h"
#include "obstacle.h"
#include "raylib.h"

float normalizeForce(float deltaTime, float speed) {
  return Constants::DELTATIME_MULTIPLIER * deltaTime * speed;
}

Obstacle generateObstacle(float x) {
  float topPillarHeight = (float)GetRandomValue(Constants::PILLARS_MIN_HEIGHT,
                                                Constants::PILLARS_MAX_HEIGHT);

  Rectangle topPillar = Rectangle{
      .x = x,
      .y = 0,
      .width = (float)Constants::PILLARS_WIDTH,
      .height = topPillarHeight,
  };

  float bottomPillarHeight = Constants::PILLARS_MAX_HEIGHT - topPillar.height;

  Rectangle bottomPillar = Rectangle{
      .x = x,
      .y = (float)Constants::GAME_HEIGHT - bottomPillarHeight,
      .width = (float)Constants::PILLARS_WIDTH,
      .height = bottomPillarHeight,
  };

  return Obstacle{.top = topPillar, .bottom = bottomPillar};
}
