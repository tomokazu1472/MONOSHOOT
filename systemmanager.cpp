#include "GV.h"


bool Calc_Fps() {
	if (System.FpsCount == 0) { //1フレーム目なら時刻を記憶
		System.StartTime = GetNowCount();
	}
	if (System.FpsCount == System.N) { //60フレーム目なら平均を計算する
		int t = GetNowCount();
		System.Fps = 1000.f / ((t - System.StartTime) / (float)System.N);
		System.FpsCount = 0;
		System.StartTime = t;
	}
	System.FpsCount++;
	return true;
}

//フレームレートの調節
void Freeze_Screen() {
	int tookTime = GetNowCount() - System.StartTime;	//かかった時間
int waitTime = System.FpsCount * 1000 / System.FPS - tookTime;	//待つべき時間
	if (waitTime > 0) {
		Sleep(waitTime);	//待機
	}
}

//キーボード・マウス情報取得
void Input_Update() {

	Keyboard::getInstance()->Update();
	Mouse::getInstance()->Update();

	mouse_x = Mouse::getInstance()->getX();
	mouse_y = Mouse::getInstance()->getY();
	mouse_Lclick = Mouse::getInstance()->getPressingCount(Mouse::LEFT_CLICK);
	mouse_Rclick = Mouse::getInstance()->getPressingCount(Mouse::RIGHT_CLICK);

}

void Window_Initialize(int x, int y, int fullscreen) {
	SetGraphMode(x, y, 32);
	ChangeWindowMode(fullscreen);
	System.Center_x = x / 2;
	System.Center_y = y / 2;
}

void Scene_Debug() {
	if (Keyboard::getInstance()->GetPressingCount(KEY_INPUT_A) > 0) {
		if (scene != eScene_Menu) {
			//Menu_Ini();
			Change_Scene(eScene_Menu);
		}
	}
	if (Keyboard::getInstance()->GetPressingCount(KEY_INPUT_D) > 0) {
		if (scene != eScene_Result) {
			//Menu_Ini();
			Change_Scene(eScene_Result);
		}
	}
	if (Keyboard::getInstance()->GetPressingCount(KEY_INPUT_S) > 0) {
		if (scene != eScene_Gameplay) {
			Ini();
			Load_stage_info("assets/info/st01.csv");
			Change_Scene(eScene_Gameplay);
		}
	}
}

void Scene_Switch() {
	Effect_Main();
	Menu_Main();
	switch (scene) {
	case eScene_Menu:
		Create_Button(eButton_NewGame, 750, 1150, 700, 800, eScene_Gameplay);
		Create_Button(eButton_HowToPlay, 750, 1150, 820, 920, eScene_HowToPlay);
		Create_Button(eButton_Exit, 1580, 1920, 970, 1080, eScene_EndProgram);
		DrawGraph(0, 0, Image_etc[1], TRUE);

		break;
	case eScene_HowToPlay:
		Create_Button(eButton_HowToPlay, 0, 300, 0, 100, eScene_Menu);
		DrawGraph(0, 0, Image_etc[2], FALSE);
		break;
	case eScene_Result:
		Create_Button(eButton_ResultToMenu, 1400, 1920, 900, 1080, eScene_Menu);

		break;
	case eScene_GameClear:
		Graph_Gameplay();

		break;
	case eScene_Gameplay:
		Player_Main();
		Enemy_Main();
		Player_shot_Main();
		Enemy_shot_Main();
		Map_Main();

		Graph_Gameplay();
		break;
	}
	Graph_Main();
}

void Scene_Main() {
	Calc_Fps();

	//Scene_Debug();

	Input_Update();
	Scene_Switch();
	Freeze_Screen();

}