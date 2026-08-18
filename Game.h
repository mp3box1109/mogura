#pragma once
#include "DxLib.h"

class Game
{
public:
    void Init();
    void Update();
    void Draw();

private:
    void DrawGround();
    void DrawHole(float x, float y, float z);
    void DrawMole(float x, float y, float z);
    void DrawPlayer();
    void DrawGameOver();

    bool moleVisible = false;

    float moleX = 0.0f;
    float moleZ = 3.0f;

    float playerX = 0.0f;
    float playerZ = 0.0f;

    int score = 0;

    int resultFont;

    int moleTimer = 0;
    int attackTimer = 0;

    int gameTimer = 120 * 60;  // 120•b
    bool gameOver = false;
};