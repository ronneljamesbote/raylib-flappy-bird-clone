#include "globals.h"
#include "libs/utils.h"
#include "obstacle.h"
#include "player.h"
#include "raylib.h"
#include "resource_dir.h"
#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <time.h>
#include <vector>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int main() {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

  InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT,
             "Flappy Bird-Like");

  SetWindowMinSize(Constants::GAME_WIDTH, Constants::GAME_HEIGHT);

  InitAudioDevice();

  SetTargetFPS(60);

  SearchAndSetResourceDir("resources");

  // Load sound fx
  Sound hitSound = LoadSound("sound/sfx_hit.wav");
  Sound pointSound = LoadSound("sound/sfx_point.wav");
  Sound wingSound = LoadSound("sound/sfx_wing.wav");

  // Seed the generator using the current time
  SetRandomSeed(time(NULL));

  // Render texture initialization, used to hold the rendering result so we can
  // easily resize it
  RenderTexture2D target =
      LoadRenderTexture(Constants::GAME_WIDTH, Constants::GAME_HEIGHT);
  SetTextureFilter(target.texture,
                   TEXTURE_FILTER_BILINEAR); // Texture scale filter to use

  // Setup user
  const int playerSize = BASE_SIZE((1));
  Player player = Player{.position = {50, Constants::GAME_HEIGHT / 2.0f},
                         .velocity = {0, 0},
                         .size = {playerSize, playerSize}};

  // Load sprite
  Texture2D playerSprite = LoadTexture("image/player_sprite.png");
  int playerFrameWidth = playerSprite.width / 4;
  int playerFrameHeight = playerSprite.height;
  // Source rectangle (part of the texture to use for drawing)
  Rectangle playerSourceRec =
      Rectangle{0.0f, 0.0f, (float)playerFrameWidth, (float)playerFrameHeight};

  Texture2D pillarSprite = LoadTexture("image/pipes.png");
  int pillarFrameWidth = pillarSprite.width / 4;
  int pillarFrameHeight = pillarSprite.height / 2;
  int pillarSpritePosition = 3;
  Rectangle pillarTopSourceRec =
      Rectangle{playerFrameWidth * (pillarSpritePosition * 2.0f), 0.0f,
                (float)pillarFrameWidth, (float)pillarFrameHeight};

  Texture2D backgroundSprite = LoadTexture("image/background.png");
  Rectangle backgroundSourceRec =
      Rectangle{0.0f, 0.0f, (float)backgroundSprite.width,
                (float)backgroundSprite.height};

  // Setup obstacles
  Vector2 pillarsVelocity = Vector2{0, 0};

  std::vector<Obstacle> obstacles(Constants::MAX_OBSTACLES);
  std::vector<float> scoreLines(Constants::MAX_OBSTACLES);

  for (int i = 0; i < std::size(obstacles); i++) {
    float obstaclePositionX =
        Constants::PILLARS_INITIAL_X + (Constants::PILLARS_HORIZONTAL_GAP * i);

    obstacles[i] = generateObstacle(obstaclePositionX);
    scoreLines[i] = obstaclePositionX + Constants::PILLARS_WIDTH;
  }

  int score = 0;
  bool gameOver = false;

  while (!WindowShouldClose()) {
    // Compute required framebuffer scaling
    float scale = MIN((float)GetScreenWidth() / Constants::GAME_WIDTH,
                      (float)GetScreenHeight() / Constants::GAME_HEIGHT);

    Rectangle playerRect;
    Rectangle pillarRectsTop[Constants::MAX_OBSTACLES];
    Rectangle pillarRectsBottom[Constants::MAX_OBSTACLES];
    bool collisions[Constants::MAX_OBSTACLES];
    bool isCollided;

    if (gameOver) {
      player.position.x = 50;
      player.position.y = Constants::GAME_HEIGHT / 2.0f;
      player.velocity.x = 0;
      player.velocity.y = 0;
      pillarsVelocity.x = 0;

      if (IsKeyPressed(KEY_R)) {
        score = 0;
        gameOver = false;
        isCollided = false;

        obstacles.clear();
        obstacles.resize(Constants::MAX_OBSTACLES);
        for (int i = 0; i < std::size(obstacles); i++) {
          float obstaclePositionX = Constants::PILLARS_INITIAL_X +
                                    (Constants::PILLARS_HORIZONTAL_GAP * i);

          obstacles[i] = generateObstacle(obstaclePositionX);
          scoreLines[i] = obstaclePositionX + Constants::PILLARS_WIDTH;
        }
      }
    } else {
      const float dt = GetFrameTime();

      if (IsKeyPressed(KEY_SPACE)) {
        player.velocity.y = -normalizeForce(dt, Constants::JUMP_FORCE);
        PlaySound(wingSound);
      } else {
        player.velocity.y = normalizeForce(dt, Constants::GRAVITY_FORCE);
        player.velocity.x = 0;
      }

      player.position.y += player.velocity.y;
      player.position.x += player.velocity.x;

      playerRect = {.x = player.position.x,
                    .y = player.position.y,
                    .width = player.size.x,
                    .height = player.size.y};

      pillarsVelocity.x = -normalizeForce(dt, Constants::PILLARS_SPEED);

      for (int i = 0; i < std::size(obstacles); i++) {
        if ((obstacles[i].top.x + obstacles[i].top.width) < 0) {
          // remove current element
          obstacles.erase(obstacles.begin() + i);

          // insert new element at the back
          if (!obstacles.empty()) {
            Obstacle lastObstacle = obstacles.back();
            int obstaclePositionX =
                lastObstacle.top.x + Constants::PILLARS_HORIZONTAL_GAP;
            obstacles.push_back(generateObstacle(obstaclePositionX));
            int lastScoreLine = scoreLines.back();
            scoreLines.push_back(obstaclePositionX + Constants::PILLARS_WIDTH);
          }
        } else {
          obstacles[i].top.x += pillarsVelocity.x;
          obstacles[i].bottom.x += pillarsVelocity.x;
          scoreLines[i] += pillarsVelocity.x;
        }
      }

      for (int i = 0; i < std::size(obstacles); i++) {
        pillarRectsTop[i] = obstacles[i].top;
        pillarRectsBottom[i] = obstacles[i].bottom;

        collisions[i] = CheckCollisionRecs(pillarRectsTop[i], playerRect) ||
                        CheckCollisionRecs(pillarRectsBottom[i], playerRect);
      }

      for (int i = 0; i < std::size(scoreLines); i++) {
        if (playerRect.x > scoreLines[i]) {
          score++;
          scoreLines.erase(scoreLines.begin() + i);
          PlaySound(pointSound);
        }
      }

      isCollided = std::find(std::begin(collisions), std::end(collisions),
                             true) != std::end(collisions);

      if (isCollided || player.position.y >= Constants::GAME_HEIGHT) {
        gameOver = true;
        PlaySound(hitSound);
      }
    }

    BeginTextureMode(target);
    {
      ClearBackground(BLUE);
      DrawTexturePro(
          backgroundSprite, backgroundSourceRec,
          Rectangle{0, 0, Constants::GAME_WIDTH, Constants::GAME_HEIGHT},
          Vector2{0, 0}, 0, WHITE);

      if (Constants::DEBUG_ENABLED) {
        DrawRectangleLinesEx(playerRect, 1.0f, isCollided ? BLACK : GREEN);
      }
      DrawTexturePro(playerSprite, playerSourceRec, playerRect,
                     Vector2{(float)playerFrameWidth - 16.0f,
                             (float)playerFrameHeight - 16.0f},
                     0, WHITE);
      for (int i = 0; i < std::size(obstacles); i++) {
        if (Constants::DEBUG_ENABLED) {
          DrawRectangleLinesEx(pillarRectsTop[i], 1.0f, RED);
          DrawRectangleLinesEx(pillarRectsBottom[i], 1.0f, RED);
          DrawLineV(Vector2{scoreLines[i], 0},
                    Vector2{scoreLines[i], Constants::GAME_HEIGHT}, BLACK);
        }
        DrawTexturePro(pillarSprite, pillarTopSourceRec, pillarRectsTop[i],
                       {0, 0}, 0, WHITE);
        DrawTexturePro(pillarSprite, pillarTopSourceRec, pillarRectsBottom[i],
                       {0, 0}, 0, WHITE);
      }

      if (!gameOver) {
        const char *currentScoreLabel = TextFormat("Score: %i", score);
        DrawText(currentScoreLabel, 30, 30, 30, WHITE);
      } else {
        int offset = 40;
        Font font = GetFontDefault();
        int fontSpacing = 2;

        const char *gameOverLabel = "GAME OVER!";
        int gameOverFontSize = 40;
        Vector2 gameOverSize =
            MeasureTextEx(font, gameOverLabel, gameOverFontSize, fontSpacing);
        Vector2 gameOverPosition = {((float)Constants::GAME_WIDTH / 2) -
                                        (gameOverSize.x / 2),
                                    ((float)Constants::GAME_HEIGHT / 2) -
                                        (gameOverSize.y / 2) - offset};
        DrawTextEx(font, gameOverLabel, gameOverPosition, gameOverFontSize,
                   fontSpacing, WHITE);

        const char *scoreLabel = TextFormat("Score: %i", score);
        int scoreFontSize = 30;
        Vector2 scoreSize =
            MeasureTextEx(font, scoreLabel, scoreFontSize, fontSpacing);
        Vector2 scorePosition = {
            ((float)Constants::GAME_WIDTH / 2) - (scoreSize.x / 2),
            (((float)Constants::GAME_HEIGHT / 2) - (scoreSize.y / 2)) +
                (gameOverSize.y + 20) - offset};
        DrawTextEx(font, scoreLabel, scorePosition, scoreFontSize, fontSpacing,
                   WHITE);

        const char *restartLabel = "Press R to restart.";
        int restartFontSize = 20;
        Vector2 restartSize =
            MeasureTextEx(font, restartLabel, restartFontSize, fontSpacing);
        Vector2 restartPosition = {
            ((float)Constants::GAME_WIDTH / 2) - (restartSize.x / 2),
            (((float)Constants::GAME_HEIGHT / 2) - (restartSize.y / 2)) +
                ((gameOverSize.y + scoreSize.y + 20 + 20)) - offset};
        DrawTextEx(font, restartLabel, restartPosition, restartFontSize,
                   fontSpacing, WHITE);
      }
    }
    EndTextureMode();

    BeginDrawing();
    {
      ClearBackground(ColorAlpha(BLACK, 0.25f)); // Clear screen background

      DrawTexturePro(
          target.texture,
          (Rectangle){0.0f, 0.0f, (float)target.texture.width,
                      (float)-target.texture.height},
          (Rectangle){
              (GetScreenWidth() - ((float)Constants::GAME_WIDTH * scale)) *
                  0.5f,
              (GetScreenHeight() - ((float)Constants::GAME_HEIGHT * scale)) *
                  0.5f,
              (float)Constants::GAME_WIDTH * scale,
              (float)Constants::GAME_HEIGHT * scale},
          (Vector2){0, 0}, 0.0f, WHITE);
    }
    EndDrawing();
  }

  UnloadRenderTexture(target);
  UnloadTexture(playerSprite);
  UnloadTexture(pillarSprite);
  UnloadTexture(backgroundSprite);
  UnloadSound(hitSound);
  UnloadSound(pointSound);
  UnloadSound(wingSound);

  CloseAudioDevice();
  CloseWindow();

  return 0;
}
