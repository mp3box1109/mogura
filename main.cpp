#include "DxLib.h"
#include "Game.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    SetGraphMode(1280, 720, 32);
    ChangeWindowMode(TRUE);

    DxLib_Init();
    SetDrawScreen(DX_SCREEN_BACK);

    Game game;
    game.Init();

    while (ProcessMessage() == 0)
    {
        ClearDrawScreen();

        game.Update();
        game.Draw();

        ScreenFlip();
    }

    DxLib_End();
    return 0;
}