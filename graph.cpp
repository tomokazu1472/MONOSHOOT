#include "GV.h"

void Graph_Cursor() {
    SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
    DrawRotaGraph2(mouse_x, mouse_y, 26, 9, 0.3, 0, Image_etc[0], TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Graph_Player() {
    SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
    DrawRotaGraph2F((float)(Player.x + System.effect_x), (float)(Player.y + System.effect_y), 64, 64, 0.6, -Player.angle + PI / 2, Image_Player[0], TRUE, TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Graph_Map() {
    //SetDrawBlendMode(DX_BLENDMODE_ALPHA, 72);
    for (int i = 0; i < MAP_IMAGE; i++) {
        DrawGraphF((float)(Map[i].mapx + Player.x + System.effect_x), (float)(Map[i].mapy + Player.y + System.effect_y), Image_Map[0], TRUE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
void Graph_Enemy() {
    SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
    int i;
    for (i = 0; i < ENEMY_MAXSPAWN; i++) {
        if (Enemy[i].flag > 0) {
            DrawRotaGraph2F((float)(Map[0].mapx + Enemy[i].x + Player.x + System.effect_x), (float)(Map[0].mapy + Enemy[i].y + Player.y + System.effect_y), 64, 64, 0.4, 0, Image_Enemy[0], TRUE, TRUE);
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Graph_Effect() {
    //DrawCircleAA(0, 0, 100, 32, color[0], TRUE);
    SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (Effect[i].flag > 0) {
            if (Effect[i].type >= 1 && Effect[i].type <= 6) {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, Effect[i].alpha);
                DrawCircleAA((float)Effect[i].x, (float)Effect[i].y, Effect[i].size, 64, Effect[i].color, TRUE);
            }
            else {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, Effect[i].alpha);
                DrawRotaGraph2F((float)(Effect[i].x + System.effect_x), (float)(Effect[i].y + System.effect_y), 32, 32,
                    Effect[i].size, Effect[i].angle, Effect[i].Image, TRUE, TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
}

void Graph_Player_shot() {
    for (int i = 0; i < PLAYER_SHOT_MAX; i++) {
        if (Player_shot[i].flag > 0) {
            SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
            DrawRotaGraph2F((float)(Map[0].mapx - Player_shot[i].x + Player.x + System.effect_x), (float)(Map[0].mapy - Player_shot[i].y + Player.y + System.effect_y), 32, 32, 0.6,
                -Player_shot[i].angle + PI / 2, Image_shot[0], TRUE, TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
}

void Graph_Enemy_shot() {
    for (int i = 0; i < ENEMY_SHOT_MAX; i++) {
        if (Enemy_shot[i].flag > 0) {
            SetDrawMode(DX_DRAWMODE_BILINEAR);//線形補完描画
            DrawRotaGraph2F((float)(Map[0].mapx - Enemy_shot[i].x + Player.x + System.effect_x), (float)(Map[0].mapy - Enemy_shot[i].y + Player.y + System.effect_y), 32, 32, 0.6,
                -Enemy_shot[i].angle + PI / 2, Image_shot[1], TRUE, TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
}

void Graph_Text() {
    for (int i = 0; i < eText_Max; i++) {
        if (Text[i].flag > 0) {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, Text[i].alpha);
            DrawStringToHandleDX((int)(Text[i].x + System.effect_x), (int)(Text[i].y + System.effect_y), Text[i].size, Text[i].size, 0.0, Text[i].mode, Text[i].text, color[0], font[Text[i].font]);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
}

void Graph_Main() {
    Graph_Text();
    Graph_Effect();
    Graph_Cursor();
}

void Graph_Gameplay() {
    Graph_Map();
    Graph_Player_shot();
    Graph_Enemy();
    Graph_Enemy_shot();
    Graph_Player();
    DrawGraphF((float)(-20 + System.effect_x), (float)(540 + System.effect_x), Image_etc[3], TRUE);
}

//デバッグ
void Debug() {
    SetFontSize(16);
    //unsigned int color = GetColor(0, 0, 0);//黒
    int i = 1;
    //DrawGraphF(0, 0, Image_etc[3], TRUE);
    DrawFormatString(WINDOWSIZE_X - 60, WINDOWSIZE_Y - 20, GetColor(0, 0, 0), "%.2f", System.Fps);

    DrawFormatString(0, 0, GetColor(0, 0, 0), "-----Player情報-----");
    DrawFormatString(0, 20, GetColor(0, 0, 0), "x : %If , y : %If", Player.x, Player.y);
    DrawFormatString(0, 40, GetColor(0, 0, 0), "angle : %If", Player.angle * 180 / PI);
    DrawFormatString(0, 60, GetColor(0, 0, 0), "cosx : %If , siny : %If", cos(Player.angle), sin(Player.angle));
    DrawFormatString(0, 80, GetColor(0, 0, 0), "distance : %If", hypot((double)(mouse_x - WINDOWSIZE_X / 2), (double)(mouse_y - WINDOWSIZE_Y / 2)));

    DrawFormatString(0, 120, GetColor(0, 0, 0), "-----Map情報-----");
    DrawFormatString(0, 140, GetColor(0, 0, 0), "count : %d", Game.stage_count);
    DrawFormatString(0, 160, GetColor(0, 0, 0), "x : %If , y : %If", Map[0].mapx, Map[0].mapy);

    DrawFormatString(0, 200, GetColor(0, 0, 0), "-----デバッグ情報-----");
    DrawFormatString(0, 220, GetColor(0, 0, 0), "mouse x : %d , y : %d", mouse_x, mouse_y);
    DrawFormatString(0, 240, GetColor(0, 0, 0), "text : %s", Text[eText_Scorenum].text);
    DrawFormatString(0, 260, GetColor(0, 0, 0), "%If", System.effect_x);
    DrawFormatString(0, 280, GetColor(0, 0, 0), "%If", System.effect_y);
    DrawFormatString(0, 300, GetColor(0, 0, 0), "%If", Map[0].mapx);
    DrawFormatString(0, 320, GetColor(0, 0, 0), "scene : %d", scene);
    DrawFormatString(0, 340, GetColor(0, 0, 0), "%If", Enemy_shot[i].x - Map[0].mapx);
    DrawFormatString(0, 360, GetColor(0, 0, 0), "%If",Player.y + Enemy_shot[i].y - Map[0].mapy);
    //DrawCircle(Enemy_shot[i].x, Enemy_shot[i].y, 100, GetColor(0, 0, 0), TRUE);
    DrawFormatString(0, 380, GetColor(0, 0, 0), "HP ; %d", Player.HP);
    DrawFormatString(0, 400, GetColor(0, 0, 0), "%d", Game.level);
    SetFontSize(96);
}
