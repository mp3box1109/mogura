#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

void Game::Init()
{
    SetCameraPositionAndTarget_UpVecY(
        VGet(0.0f, 16.0f, -18.0f),
        VGet(0.0f, 0.0f, 6.0f)
    );

    SetCameraNearFar(0.1f, 1000.0f);

    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    srand((unsigned int)time(nullptr));

    resultFont = CreateFontToHandle(
        "Arial",
        48,
        3,
        DX_FONTTYPE_NORMAL
    );
}

void Game::Update()
{
    if (gameOver)
    {
        int screenW, screenH;
        GetDrawScreenSize(&screenW, &screenH);

        // GAME OVER
        int gameOverWidth = GetDrawStringWidthToHandle(
            "GAME OVER",
            -1,
            resultFont
        );

        DrawStringToHandle(
            (screenW - gameOverWidth) / 2,
            screenH / 2 - 80,
            "GAME OVER",
            GetColor(255, 50, 50),
            resultFont
        );

        // 最終スコア
        char resultText[64];
        sprintf_s(resultText, "FINAL SCORE : %d", score);

        int scoreWidth = GetDrawStringWidthToHandle(
            resultText,
            -1,
            resultFont
        );

        DrawStringToHandle(
            (screenW - scoreWidth) / 2,
            screenH / 2,
            resultText,
            GetColor(255, 255, 0),
            resultFont
        );
        DrawGameOver();
        return;
    }

    gameTimer--;

    if (gameTimer <= 0)
    {
        gameTimer = 0;
        gameOver = true;
        return;
    }
    // =========================
    // プレイヤー移動
    // =========================

    float speed = 0.10f;

    if (CheckHitKey(KEY_INPUT_LEFT))
        playerX -= speed;

    if (CheckHitKey(KEY_INPUT_RIGHT))
        playerX += speed;

    if (CheckHitKey(KEY_INPUT_UP))
        playerZ += speed;

    if (CheckHitKey(KEY_INPUT_DOWN))
        playerZ -= speed;

    // 移動範囲
    if (playerX < -7.0f) playerX = -7.0f;
    if (playerX > 7.0f) playerX = 7.0f;
    if (playerZ < 0.0f) playerZ = 0.0f;
    if (playerZ > 12.0f) playerZ = 12.0f;

    // =========================
    // モグラ出現
    // =========================

    moleTimer++;

    // =========================
 // モグラ出現速度
 // =========================

    int spawnInterval;

    // 残り時間から経過時間を計算
    int elapsedTime = 120 - (gameTimer / 60);

    // 30秒ごとに出現速度アップ
    if (elapsedTime < 30)
    {
        spawnInterval = 180;   // 3秒
    }
    else if (elapsedTime < 60)
    {
        spawnInterval = 150;   // 2.5秒
    }
    else if (elapsedTime < 90)
    {
        spawnInterval = 120;    // 2秒
    }
    else
    {
        spawnInterval = 90;    // 1.5秒
    }

    moleTimer++;

    if (moleTimer >= spawnInterval)
    {
        moleTimer = 0;

        // ランダムな穴を選択
        int hole = rand() % 9;

        switch (hole)
        {
        case 0:
            moleX = -5.0f;
            moleZ = 2.0f;
            break;

        case 1:
            moleX = 0.0f;
            moleZ = 2.0f;
            break;

        case 2:
            moleX = 5.0f;
            moleZ = 2.0f;
            break;

        case 3:
            moleX = -5.0f;
            moleZ = 6.0f;
            break;

        case 4:
            moleX = 0.0f;
            moleZ = 6.0f;
            break;

        case 5:
            moleX = 5.0f;
            moleZ = 6.0f;
            break;

        case 6:
            moleX = -5.0f;
            moleZ = 10.0f;
            break;

        case 7:
            moleX = 0.0f;
            moleZ = 10.0f;
            break;

        case 8:
            moleX = 5.0f;
            moleZ = 10.0f;
            break;
        }

        moleVisible = true;
    }


    // =========================
    // モグラ退場
    // =========================

    if (moleVisible)
    {
        attackTimer++;

        // 約3秒で退場
        if (attackTimer >= 180)
        {
            moleVisible = false;
            attackTimer = 0;
        }
    }


    // =========================
    // 攻撃
    // =========================

    static bool oldSpace = false;

    bool space = CheckHitKey(KEY_INPUT_SPACE);

    // スペースを押した瞬間だけ攻撃
    if (space && !oldSpace && moleVisible)
    {
        float dx = playerX - moleX;
        float dz = playerZ - moleZ;

        float distance = sqrtf(dx * dx + dz * dz);

        // モグラとの距離が3以内ならヒット
        if (distance <= 3.0f)
        {
            score += 100;

            moleVisible = false;
            attackTimer = 0;
        }
    }

    oldSpace = space;
}

void Game::Draw()
{
    DrawGround();

    // 9個の穴
    DrawHole(-5.0f, 0.0f, 2.0f);
    DrawHole(0.0f, 0.0f, 2.0f);
    DrawHole(5.0f, 0.0f, 2.0f);

    DrawHole(-5.0f, 0.0f, 6.0f);
    DrawHole(0.0f, 0.0f, 6.0f);
    DrawHole(5.0f, 0.0f, 6.0f);

    DrawHole(-5.0f, 0.0f, 10.0f);
    DrawHole(0.0f, 0.0f, 10.0f);
    DrawHole(5.0f, 0.0f, 10.0f);

    // モグラ
    if (moleVisible)
    {
        DrawMole(moleX, 1.5f, moleZ);
    }

    // プレイヤー
    DrawPlayer();

    // UI
    DrawString(
        20,
        20,
        "MOLE GAME",
        GetColor(255, 255, 255)
    );
    char timeText[64];

    sprintf_s(timeText, "TIME : %d", gameTimer / 60);

    DrawString(
        20,
        110,
        timeText,
        GetColor(255, 255, 255)
    );
    char scoreText[64];
    sprintf_s(scoreText, "SCORE : %d", score);

    DrawString(
        20,
        50,
        scoreText,
        GetColor(255, 255, 0)
    );

    DrawString(
        20,
        80,
        "Arrow : Move   Space : Attack",
        GetColor(255, 255, 255)
    );
    if (gameOver)
    {
        DrawGameOver();
        return;
    }
}

void Game::DrawGround()
{
    DrawTriangle3D(
        VGet(-15.0f, 0.0f, 0.0f),
        VGet(15.0f, 0.0f, 0.0f),
        VGet(-15.0f, 0.0f, 20.0f),
        GetColor(80, 160, 80),
        TRUE
    );

    DrawTriangle3D(
        VGet(15.0f, 0.0f, 0.0f),
        VGet(15.0f, 0.0f, 20.0f),
        VGet(-15.0f, 0.0f, 20.0f),
        GetColor(80, 160, 80),
        TRUE
    );
}

void Game::DrawHole(float x, float y, float z)
{
    DrawSphere3D(
        VGet(x, y - 0.3f, z),
        1.5f,
        20,
        GetColor(40, 20, 10),
        GetColor(40, 20, 10),
        TRUE
    );
}

void Game::DrawMole(float x, float y, float z)
{
    DrawSphere3D(
        VGet(x, y, z),
        1.5f,
        20,
        GetColor(150, 90, 40),
        GetColor(150, 90, 40),
        TRUE
    );

    DrawSphere3D(
        VGet(x - 0.5f, y + 0.4f, z - 1.3f),
        0.2f,
        10,
        GetColor(0, 0, 0),
        GetColor(0, 0, 0),
        TRUE
    );

    DrawSphere3D(
        VGet(x + 0.5f, y + 0.4f, z - 1.3f),
        0.2f,
        10,
        GetColor(0, 0, 0),
        GetColor(0, 0, 0),
        TRUE
    );
}

void Game::DrawPlayer()
{
    // プレイヤーを青い球で表示
    DrawSphere3D(
        VGet(playerX, 0.8f, playerZ),
        0.5f,
        16,
        GetColor(50, 100, 255),
        GetColor(50, 100, 255),
        TRUE
    );
}

void Game::DrawGameOver()
{
    // GAME OVER
    DrawString(
        560,
        500,
        "GAME OVER",
        GetColor(255, 50, 50)
    );

    // FINAL SCORE
    char resultText[64];
    sprintf_s(resultText, "FINAL SCORE : %d", score);

    DrawString(
        520,
        550,
        resultText,
        GetColor(255, 255, 0)
    );
}