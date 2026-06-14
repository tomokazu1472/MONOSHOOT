#include "DxLib.h"
#include "define.h"
#include "math.h"
#include "mouse.h"
#include "keyboard.h"

#ifdef GLOBAL_INSTANCE

#define GLOBAL

#else

#define GLOBAL extern 

#endif

#include "function.h"

GLOBAL int mouse_x;
GLOBAL int mouse_y;
GLOBAL int mouse_Lclick;
GLOBAL int mouse_Rclick;

GLOBAL int Image_Player[2];
GLOBAL int Image_Map[5];
GLOBAL int Image_Enemy[5];
GLOBAL int Image_Effect[10];
GLOBAL int Image_shot[2];
GLOBAL int Image_etc[10];

GLOBAL int scene;

GLOBAL unsigned int color[20];
GLOBAL int font[5];
GLOBAL LPCSTR font_path;

GLOBAL int Screen_EffectCount[2];
GLOBAL int Screen_BlackFlag;
GLOBAL int score_count;

GLOBAL System_t System;
GLOBAL Cursor_t Cursor;
GLOBAL Player_t Player;
GLOBAL Game_t Game;
GLOBAL BGM_t BGM[BGMPLAY_MAX];
GLOBAL Sound_t Sound[SOUNDPLAY_MAX];
GLOBAL Text_t Text[eText_Max];
GLOBAL Button_t Button[eButton_Max];
GLOBAL Player_shot_t Player_shot[PLAYER_SHOT_MAX];
GLOBAL Enemy_shot_t Enemy_shot[ENEMY_SHOT_MAX];
GLOBAL Map_t Map[MAP_IMAGE];
GLOBAL Enemy_order_t Enemy_order[ENEMY_ORDER_MAX];
GLOBAL Enemy_t Enemy[ENEMY_MAXSPAWN];
GLOBAL Effect_t Effect[EFFECT_MAX];

