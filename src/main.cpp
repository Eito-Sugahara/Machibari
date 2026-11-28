#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <map>
#include <raylib.h>
#include <string>
#include <vector>

int RADIUS = 50;
int LENGTH = 50;
int SPIKERADIUS = 8;
int ROTATESPEED_I = 30;
float ROTATESPEED = 30.0f;

int SCREEN_WIDTH = 525;
int SCREEN_HEIGHT = 700;

void DrawTextCentered(const char *text, Vector2 centerPos, int fontSize,
                      Color tint) {
  // 1. テキストの描画サイズ（幅と高さ）を取得
  Vector2 textSize = MeasureTextEx(GetFontDefault(), text, fontSize, 0);

  // 2. 中心座標から幅と高さの半分を引いて、左上の描画開始座標を計算
  Vector2 drawPos = {centerPos.x - (textSize.x / 2.0f),
                     centerPos.y - (textSize.y / 2.0f)};

  // 3. 描画を実行
  DrawText(text, drawPos.x, drawPos.y, fontSize, tint);
}

std::map<std::string, int *> options = {{"--radius", &RADIUS},
                                        {"--length", &LENGTH},
                                        {"--spike-radius", &SPIKERADIUS},
                                        {"--rotate-speed", &ROTATESPEED_I},
                                        {"--screen-width", &SCREEN_WIDTH},
                                        {"--screen-height", &SCREEN_HEIGHT}};

int main(int argc, char *argv[]) {
  for (int i = 1; i < argc; i += 2) {
    auto it = options.find(argv[i]);
    if (it != options.end()) {
      if (it->second != nullptr) {
        *(it->second) = std::stoi(argv[i + 1]);
      }
    }
  }
    
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Machibari Game");

  ROTATESPEED = (float)ROTATESPEED_I;

  std::vector<float> spikes = {};

  Vector2 screenCenter = {(float)(SCREEN_WIDTH / 2.0),
                          (float)(SCREEN_HEIGHT / 2.0)};

  bool gameover = false;
  bool restart = true;
  float angle = 0;

  bool canThrow = true;
  float spike_y = (float)(SCREEN_HEIGHT - 50.0f);
  while (!WindowShouldClose()) {
    if (restart) {
      spikes.clear();
      gameover = false;
      gameover_ok = false;
      restart = false;
    }
    angle += ROTATESPEED * GetFrameTime();

    if (angle >= 360.0f)
      angle -= 360.0f;

    for (int i = 0; i < spikes.size(); i++) {
      spikes[i] += ROTATESPEED * GetFrameTime();
      if (spikes[i] >= 360.0f)
        spikes[i] -= 360.0f;
    }

    if (!canThrow) {
      if (spike_y - LENGTH <= screenCenter.y + RADIUS) {
        canThrow = true;
        spike_y = (float)(SCREEN_HEIGHT - 50.0f);
      } else {
        spike_y -= ((screenCenter.y + RADIUS) / 3.0f * 15.0f) * GetFrameTime();
      }
    }

    BeginDrawing();
    ClearBackground(BLACK);

    DrawCircleV(screenCenter, RADIUS, WHITE);
    char spikes_text[22] = {'\0'};
    std::sprintf(spikes_text, "%d", spikes.size());
    DrawTextCentered(spikes_text, screenCenter, RADIUS / 2, BLACK);

    for (int i = 0; i < spikes.size(); i++) {
      Vector2 whereSpike = {
          (float)(screenCenter.x +
                  std::cos(spikes[i] * DEG2RAD) * (RADIUS + LENGTH)),
          (float)(screenCenter.y +
                  std::sin(spikes[i] * DEG2RAD) * (RADIUS + LENGTH))};
      if (gameover && i == spikes.size() - 1) {
        DrawCircleV(whereSpike, SPIKERADIUS, RED);
        Vector2 whereSpikeOn = {
            (float)(screenCenter.x + std::cos(spikes[i] * DEG2RAD) * RADIUS),
            (float)(screenCenter.y + std::sin(spikes[i] * DEG2RAD) * RADIUS)};
        DrawLineV(whereSpike, whereSpikeOn, RED);
        continue;
      }
      DrawCircleV(whereSpike, SPIKERADIUS, RAYWHITE);
      Vector2 whereSpikeOn = {
          (float)(screenCenter.x + std::cos(spikes[i] * DEG2RAD) * RADIUS),
          (float)(screenCenter.y + std::sin(spikes[i] * DEG2RAD) * RADIUS)};
      DrawLineV(whereSpike, whereSpikeOn, RAYWHITE);
    }

    if (gameover) {
      DrawTextCentered("GAME OVER", {screenCenter.x, screenCenter.y - 50}, 50,
                       LIME);
      DrawTextCentered("PRESS SPACE KEY TO RESTART THE GAME",
                       {screenCenter.x, screenCenter.y + 20}, 20, ORANGE);  
      EndDrawing();
      if (IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
          spikes.clear();
          gameover = false;
          restart = false;
      }
      continue;
    }
    Vector2 throw_spike = {screenCenter.x, spike_y};
    DrawCircleV(throw_spike, SPIKERADIUS, RAYWHITE);
    Vector2 end_of_line = {screenCenter.x, throw_spike.y - LENGTH};
    DrawLineV(throw_spike, end_of_line, RAYWHITE);
    EndDrawing();

    if (IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      canThrow = false;
      Vector2 whereSpike = {(float)(screenCenter.x + std::cos(90.0f * DEG2RAD) *
                                                         (RADIUS + LENGTH)),
                            (float)(screenCenter.y + std::sin(90.0f * DEG2RAD) *
                                                         (RADIUS + LENGTH))};
      for (float a : spikes) {
        Vector2 existingSpike = {
            (float)(screenCenter.x + std::cos(a * DEG2RAD) * (RADIUS + LENGTH)),
            (float)(screenCenter.y +
                    std::sin(a * DEG2RAD) * (RADIUS + LENGTH))};
        if (CheckCollisionCircles(whereSpike, SPIKERADIUS, existingSpike,
                                  SPIKERADIUS)) {
          gameover = true;
        }
      }
      spikes.push_back(90.0f);
    }

    if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
      restart = true;
    }
  }
}
