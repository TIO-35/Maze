#include "DxLib.h"
#include "Screen.h"
#include "Maze.h"
#include <iostream>
#include "Input.h"
//#include <chrono>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	SetGraphMode(Screen::WIDTH, Screen::HEIGHT, 32);
	SetOutApplicationLogValidFlag(FALSE); // ログを出さない

	SetMainWindowText(Screen::WINDOW_NAME);
	SetWindowSizeExtendRate(Screen::WINDOW_EXTEND);
	ChangeWindowMode(Screen::WINDOW_MODE); // Windowモードの場合

	SetBackgroundColor(Screen::BG_R, Screen::BG_G, Screen::BG_B);

	if (DxLib_Init() == -1)		// ＤＸライブラリ初期化処理
	{
		return -1;			// エラーが起きたら直ちに終了
	}

	//auto start = std::chrono::steady_clock::now();
	//double target_seconds = 0.5; // 0.5秒後に実行したい

	Maze* map = new Maze(25,25);
	while (1)
	{
		ClearDrawScreen();

		for (int y = 0;y < map->GetSize().h;y++)
		{
			for (int x = 0;x < map->GetSize().w;x++)
			{
				if (map->GetTile(x, y) == Way)
				{
					DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, GetColor(128, 0, 128), true);
				}
				else if (map->GetTile(x, y) == Start) 
				{
					DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, GetColor(0, 128, 0), true);
				}
				else if (map->GetTile(x, y) == Goal)
				{
					DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, GetColor(128, 128, 0), true);
				}
				if (map->GetTile(x, y) == Root)
				{
					DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, GetColor(64, 64,0 ), true);
				}
				else 
				{

				}
				//if(CheckHitKey(KEY_INPUT_SPACE))
				//{
				//	//auto now = std::chrono::steady_clock::now();
				//	// 経過時間を計算
				//	//std::chrono::duration<double> elapsed = now - start;
				//	//if (elapsed.count() >= target_seconds)
				//	//{
				//		if (map->GetTile(x, y) == Root)
				//		{
				//			DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, GetColor(0, 64, 128), true);
				//		}
				//		else
				//		{

				//		}
				//	//}
				//	
				//}
				
			}
		}

		ScreenFlip();

		if (CheckHitKey(KEY_INPUT_ESCAPE))
		{
			break;
		}
	}
};