#include "GV.h"

void First_Ini() {
    SetMainWindowText("MONOSHOOT");
    SetDrawScreen(DX_SCREEN_BACK); //ウィンドウモード変更と初期化と裏画面設定
    Window_Initialize(WINDOWSIZE_X, WINDOWSIZE_Y, FALSE);
    SetBackgroundColor(234, 238, 222);
    SetWindowSizeChangeEnableFlag(TRUE);
    SetWaitVSyncFlag(FALSE);
    memset(&System, 0, sizeof(System_t));
    memset(&Cursor, 0, sizeof(Cursor_t));
    memset(&Player, 0, sizeof(Player_t));
    memset(&Game, 0, sizeof(Game_t));
    memset(&Sound, 0, sizeof(Sound_t) * SOUNDPLAY_MAX);
    memset(&BGM, 0, sizeof(BGM_t) * BGMPLAY_MAX);
    memset(&Text, 0, sizeof(Text_t) * eText_Max);
    memset(&Button, 0, sizeof(Button_t) * eButton_Max);
    memset(Player_shot, 0, sizeof(Player_shot_t) * PLAYER_SHOT_MAX);
    memset(Enemy_shot, 0, sizeof(Enemy_shot_t) * ENEMY_SHOT_MAX);
    memset(&Map, 0, sizeof(Map_t) * MAP_IMAGE);
    memset(Enemy_order, 0, sizeof(Enemy_order_t) * ENEMY_ORDER_MAX);
    memset(Enemy, 0, sizeof(Enemy_t) * ENEMY_MAXSPAWN);
    memset(&Effect, 0, sizeof(Effect_t) * EFFECT_MAX);
    System.N = 60;
    System.FPS = 60;
    score_count = 0;
    SetFontSize(96);
}

void Ini() {
    memset(&Player, 0, sizeof(Player_t));
    memset(&Game, 0, sizeof(Game_t));
    memset(Enemy, 0, sizeof(Enemy_t) * ENEMY_MAXSPAWN);
    memset(&Map, 0, sizeof(Map_t) * MAP_IMAGE);
    memset(Player_shot, 0, sizeof(Player_shot_t) * PLAYER_SHOT_MAX);
    memset(Enemy_shot, 0, sizeof(Enemy_shot_t) * ENEMY_SHOT_MAX);
    memset(Enemy, 0, sizeof(Enemy_t) * ENEMY_MAXSPAWN);


    Player.count = 0;
    Player.angle = PI / 2;
    Player.shift_x = 0;
    Player.shift_y = 0;
    Player.HP = 50;
    Game.level = 1;
    score_count = 0;

    Set_MapPos(-960, -540);

}
