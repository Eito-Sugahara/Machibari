#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <map>
#include <raylib.h>
#include <string>
#include <vector>

int RADIUS = 70;
int LENGTH = 80;
int SPIKERADIUS = 10;
int ROTATESPEED_I = 30;
float ROTATESPEED = 30.0f;

constexpr int SCREEN_WIDTH = 640;
constexpr int SCREEN_HEIGHT = 480;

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
                                        {"--rotate-speed", &ROTATESPEED_I}};

int main(int argc, char *argv[]) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Machibari Game");

  for (int i = 1; i < argc; i += 2) {
    auto it = options.find(argv[i]);
    if (it != options.end()) {
      if (it->second != nullptr) {
        *(it->second) = std::stoi(argv[i + 1]);
      }
    }
  }

  ROTATESPEED = (float)ROTATESPEED_I;

  std::vector<float> spikes = {};

  Vector2 screenCenter = {(float)(SCREEN_WIDTH / 2.0),
                          (float)(SCREEN_HEIGHT / 2.0)};

  bool gameover = false;
  float angle = 0;
  while (!WindowShouldClose()) {
    if (gameover) {
      if (IsKeyPressed(KEY_SPACE)) {
        spikes.clear();
        gameover = false;
      }
      continue;
    }
    angle += ROTATESPEED * GetFrameTime();

    if (angle >= 360.0f)
      angle -= 360.0f;

    for (int i = 0; i < spikes.size(); i++) {
      spikes[i] += ROTATESPEED * GetFrameTime();
      if (spikes[i] >= 360.0f)
        spikes[i] -= 360.0f;
    }

    std::cout << "angle: " << angle << ", vec: ";
    for (const auto &x : spikes) {
      std::cout << x << " ";
    }
    std::cout << std::endl;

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
      DrawCircleV(whereSpike, SPIKERADIUS, RAYWHITE);
      Vector2 whereSpikeOn = {
          (float)(screenCenter.x + std::cos(spikes[i] * DEG2RAD) * RADIUS),
          (float)(screenCenter.y + std::sin(spikes[i] * DEG2RAD) * RADIUS)};
      DrawLineV(whereSpike, whereSpikeOn, RAYWHITE);
    }

    Vector2 throw_spike = {screenCenter.x, (float)(SCREEN_WIDTH - 50.0f)};
    DrawCircleV(throw_spike, SPIKERADIUS, RAYWHITE);
    Vector2 end_of_line = {screenCenter.x, throw_spike.y - LENGTH};
    DrawLineV(throw_spike, end_of_line, RAYWHITE);
    EndDrawing();

    if (IsKeyPressed(KEY_SPACE)) {
      spikes.push_back(angle);
      std::sort(spikes.begin(), spikes.end());
      auto it = std::find(spikes.begin(), spikes.end(), angle);
      auto pre_it = std::prev(it, 1);
      auto next_it = std::next(it, 1);
      Vector2 preSpike = {(float)(screenCenter.x + std::cos(*pre_it * DEG2RAD) *
                                                       (RADIUS * LENGTH)),
                          (float)(screenCenter.y + std::sin(*pre_it * DEG2RAD) *
                                                       (RADIUS * LENGTH))};
      Vector2 whereSpike = {(float)(screenCenter.x + std::cos(angle * DEG2RAD) *
                                                         (RADIUS + LENGTH)),
                            (float)(screenCenter.y + std::sin(angle * DEG2RAD) *
                                                         (RADIUS + LENGTH))};
      Vector2 nextSpike = {
          (float)(screenCenter.x +
                  std::cos(*next_it * DEG2RAD) * (RADIUS + LENGTH)),
          (float)(screenCenter.y +
                  std::sin(*next_it * DEG2RAD) * (RADIUS * LENGTH))};
      if (CheckCollisionCircles(preSpike, SPIKERADIUS, whereSpike,
                                SPIKERADIUS) ||
          CheckCollisionCircles(whereSpike, SPIKERADIUS, nextSpike,
                                SPIKERADIUS)) {
        gameover = true;
      }
    }
  }
}
