#define GLOBAL_INSTANCE
#include "GV.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    First_Ini();
    DxLib_Init();
    Load();
    SetMouseDispFlag(FALSE);
    Change_Scene(eScene_Menu);

    while (ScreenFlip() == 0 && ProcessMessage() == 0 && ClearDrawScreen() == 0 && scene != eScene_EndProgram) {

        Scene_Main();
        //Debug();
    }

	Unload();
    DxLib_End(); // DXƒ‰ƒCƒuƒ‰ƒŠI—¹ˆ—
    return 0;
}
