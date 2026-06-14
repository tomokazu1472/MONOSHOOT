#include "GV.h"

void DrawStringToHandleDX(int x, int y, double sizex, double sizey, double angle, int mode, const char* string, unsigned int Color, int FontHandle) {
    switch (mode) {
    default:
        DrawExtendStringToHandle((int)x, (int)y, sizex, sizey, string, Color, FontHandle);
        break;
    case 1:
        DrawRotaStringToHandle((int)(x - (GetDrawStringWidth(string, (int)strlen(string)) * sizex)), y, sizex, sizey, 0, 0, angle, Color, FontHandle, Color, FALSE, string);
        break;
    case 2:
        DrawRotaStringToHandle((int)(x - (GetDrawStringWidth(string, (int)strlen(string)) / 2.0 * sizex)), (int)(y - 96 / 2.0 * sizey),
            sizex, sizey, 0, 0, angle, Color, FontHandle, Color, FALSE, string);
        break;
    }
}

void Change_Scene(int changescene) {
    memset(&Text, 0, sizeof(Text_t) * eText_Max);

    switch (changescene) {
    case eScene_Menu:
        Unload_BGM(0);
        if (GetRand(10) > 6) {
            Play_BGM("assets/sound/bgm2.wav", 0);
        }
        else {
            Play_BGM("assets/sound/bgm3.wav", 0);
        }
        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_NewGame:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 3;
                Text[i].x = 1000;
                Text[i].y = 750;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "Game Start");
                break;
            case eText_HowToPlay:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 3;
                Text[i].x = 1020;
                Text[i].y = 870;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "あそびかた");
                break;
            case eText_Exit:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 2;
                Text[i].x = 1830;
                Text[i].y = 1020;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "ゲーム終了");
                break;
            }
        }
        break;
    case eScene_StageSelect:
        StopSoundMem(BGM[0].Handle);
        break;
    case eScene_Result:
        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_Result:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 4;
                Text[i].x = 960;
                Text[i].y = 200;
                Text[i].size = 1.2;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "Result");
                break;
            case eText_Score:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 3;
                Text[i].x = 960;
                Text[i].y = 450;
                Text[i].size = 0.8;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "Total Score");
                break;
            case eText_Scorenum:
                Text[i].flag = 1;
                Text[i].mode = 2;
                Text[i].font = 3;
                Text[i].x = 960;
                Text[i].y = 600;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "%d", 0);
                break;
            case eText_ResultToMenu:
                Text[i].flag = 1;
                Text[i].mode = 1;
                Text[i].font = 2;
                Text[i].x = 1750;
                Text[i].y = 900;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "Back To Menu");
                break;
            }
        }
        break;
    case eScene_GameClear:
        Unload_BGM(0);
        PlaySoundMem(Sound[0].Handle, DX_PLAYTYPE_BACK);
        break;
    case eScene_Gameplay:
        Ini();
        Load_stage_info("assets/info/st01.csv");
        Unload_BGM(0);
        Play_BGM("assets/sound/bgm1.wav", 0);

        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_HP:
                Text[i].flag = 1;
                Text[i].mode = 0;
                Text[i].font = 2;
                Text[i].x = 50;
                Text[i].y = 950;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "HP : %d", Player.HP);
                break;
            case eText_ScoreNow:
                Text[i].flag = 1;
                Text[i].mode = 0;
                Text[i].font = 2;
                Text[i].x = 50;
                Text[i].y = 850;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0; 
                sprintf_s(Text[i].text, "Score : %d", Game.score);
                break;
            case eText_level:
                Text[i].flag = 1;
                Text[i].mode = 0;
                Text[i].font = 2;
                Text[i].x = 50;
                Text[i].y = 750;
                Text[i].size = 1.0;
                Text[i].alpha = 256;
                Text[i].count = 0;
                sprintf(Text[i].text, "Level %d", Game.level);
                break;
            }
        }
        break;
    }
    scene = changescene;
}

void Text_Main() {
    switch (scene) {
    case eScene_Menu:
        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_NewGame:
                Text[i].alpha = (int)(256 - (double)Button[eButton_NewGame].count / 30 * 256);
                Text[i].size = cos((PI / 2) * Button[eButton_NewGame].count / 30);
                break;
            case eText_HowToPlay:
                Text[i].alpha = (int)(256 - (double)Button[eButton_HowToPlay].count / 30 * 256);
                Text[i].size = cos((PI / 2) * Button[eButton_HowToPlay].count / 30);
                break;
            }
        }
        break;
    case eScene_Gameplay:
        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_HP:
                sprintf(Text[i].text, "HP : %d", Player.HP);
                break;
            case eText_ScoreNow:
                sprintf(Text[i].text, "Score : %d", Game.score);
                break;
            case eText_level:
                sprintf(Text[i].text, "Level %d", Game.level);
                break;
            }
        }
        break;
    case eScene_GameClear:
        break;
    case eScene_HowToPlay:
        break;
    case eScene_Result:
        for (int i = 0; i < eText_Max; i++) {
            switch (i) {
            case eText_Scorenum:
                Text[i].count++;
                if (Text[i].count < 80) {
                    if (Text[i].count > 20) {
                        score_count += (int)((Game.score - 20) / 60);
                        sprintf(Text[i].text, "%d", score_count);
                    }
                }
                else {
                    sprintf(Text[i].text, "%d", Game.score);
                    score_count = 0;
                }
                break;
            case eText_Result:
                Text[i].count++;
                if (Text[i].count < 30) {
                    Text[i].x = (int)(960 + (sin((PI / 2) * Text[i].count / 30) - 1) * -100);
                    Text[i].alpha = (int)(sin((PI / 2) * Text[i].count / 30) * 256);
                }
                else {
                    Text[i].x = 960;
                }
                break;
            case eText_Score:
                Text[i].count++;
                if (Text[i].count < 40) {
                    if (Text[i].count > 10) {
                        Text[i].x = (int)(1000 + (sin((PI / 2) * (Text[i].count - 10) / 30) - 1) * -100);
                        Text[i].alpha = (int)(sin((PI / 2) * (Text[i].count - 10) / 30) * 256);
                    }
                    else {
                        Text[i].alpha = 0;
                    }
                }
                else {
                    Text[i].x = 1000;
                }
                break;
            case eText_ResultToMenu:
                Text[i].count++;
                if (Text[i].count < 130) {
                    if (Text[i].count > 100) {
                        Text[i].alpha = (int)(sin((PI / 2) * (Text[i].count - 100) / 30) * 256);
                        Text[i].x = 2050 + (Button[eButton_ResultToMenu].count * Button[eButton_ResultToMenu].count);
                    }
                    else {
                        Text[i].alpha = 0;
                    }
                }
                else {
                    Text[i].x = 2050 + (Button[eButton_ResultToMenu].count * Button[eButton_ResultToMenu].count);
                }
                break;
            }
        }
        break;
    }


    //DrawRotaStringToHandle(800, 400, 1.0, 1.0, 0, 0, 0, color[0], font[1], color[0], FALSE, test1);
}

void Create_Button(int name, int x, int x2, int y, int y2, int function) {

    //当たり判定チェック
    //DrawBoxAA((float)x, (float)y, (float)x2, (float)y2, color[1], TRUE);


    if ((mouse_x > x && mouse_x < x2 && mouse_y > y && mouse_y < y2) && mouse_Lclick > 0) {
        Button[name].click_count++;
    }

    if (Button[name].click_count > 0 && mouse_Lclick == 0) {
        Button[name].click_count = 0;
        if (mouse_x > x && mouse_x < x2 && mouse_y > y && mouse_y < y2) {
            Button[name].flag = 1;
        }
    }

    if (Button[name].count < 30 && Button[name].flag == 1) {
        //scene = eScene_StageSelect;
        Button[name].count++;
    }

    if (Button[name].count >= 30 && Button[name].flag == 1) {
        Change_Scene(function);
        Button[name].count = 0;
        Button[name].flag = 0;
    }
}

void Menu_Main() {
    Text_Main();
}
