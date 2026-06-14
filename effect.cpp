#include "GV.h"

//自機ショットの登録可能番号を返す
int search_avalable_num_Effect() {
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (Effect[i].flag == 0)
            return i;
    }
    return -1;
}

//通常ショット登録
void enter_Effect(int i, double x, double y) {
    int j, k, l;
    switch (i) {
    case eEffect_ScreenShake:
        Screen_EffectCount[0] = 15; //Screen_effect[0].count を0以上の任意の値に設定するとエフェクト発動
        break;
    case eEffect_Transition_A:
        if ((j = search_avalable_num_Effect()) != -1) {
            Effect[j].flag = 1;
            Effect[j].count = 0;
            Effect[j].size = 0;
            Effect[j].alpha = 255;
            Effect[j].type = i;
            Effect[j].color = color[5];
            Effect[j].x = x;
            Effect[j].y = y;

            if ((k = search_avalable_num_Effect()) != -1) {
                Effect[k].flag = 1;
                Effect[k].count = 0;
                Effect[k].size = 0;
                Effect[k].alpha = 255;
                Effect[k].type = eEffect_Transition_A2;
                Effect[k].color = color[6];
                Effect[k].x = x;
                Effect[k].y = y;
            }

            if ((l = search_avalable_num_Effect()) != -1) {
                Effect[l].flag = 1;
                Effect[l].count = 0;
                Effect[l].size = 0;
                Effect[l].alpha = 255;
                Effect[l].type = eEffect_Transition_A3;
                Effect[l].color = color[2];
                Effect[l].x = x;
                Effect[l].y = y;
            }
        }
        break;
    case eEffect_Transition_B:
        if ((j = search_avalable_num_Effect()) != -1) {
            Effect[j].flag = 1;
            Effect[j].count = 0;
            Effect[j].size = 0;
            Effect[j].alpha = 255;
            Effect[j].type = i;
            Effect[j].color = color[4];
            Effect[j].x = x;
            Effect[j].y = y;

            if ((k = search_avalable_num_Effect()) != -1) {
                Effect[k].flag = 1;
                Effect[k].count = 0;
                Effect[k].size = 0;
                Effect[k].alpha = 255;
                Effect[k].type = eEffect_Transition_B2;
                Effect[k].color = color[0];
                Effect[k].x = x;
                Effect[k].y = y;
            }

            if ((l = search_avalable_num_Effect()) != -1) {
                Effect[l].flag = 1;
                Effect[l].count = 0;
                Effect[l].size = 0;
                Effect[l].alpha = 255;
                Effect[l].type = eEffect_Transition_B3;
                Effect[l].color = color[2];
                Effect[l].x = x;
                Effect[l].y = y;
            }
        }
        break;
    case eEffect_MouseClick:
        if ((j = search_avalable_num_Effect()) != -1) {
            Effect[j].Image = Image_Effect[1];
            Effect[j].flag = 1;
            Effect[j].count = 0;
            Effect[j].size = 0;
            Effect[j].alpha = 240;
            Effect[j].type = i;
            Effect[j].x = mouse_x;
            Effect[j].y = mouse_y;
        }
        break;
    case eEffect_Shothit:
        if ((j = search_avalable_num_Effect()) != -1) {
            Effect[j].Image = Image_Effect[2];
            Effect[j].flag = 1;
            Effect[j].count = 0;
            Effect[j].size = 0;
            Effect[j].alpha = 240;
            Effect[j].type = i;
            Effect[j].x = x;
            Effect[j].y = y;
        }
        break;
    }
    //se_flag[2] = 1;//発射音オン
}

//クリックエフェクト登録
void enter_Effect_click() {
    if (mouse_Lclick == 1) {
        enter_Effect(eEffect_MouseClick);
    }
    //se_flag[2] = 1;//発射音オン
}
void calc_Screen_effect() {
    //画面の揺れエフェクト
    int shake_x, shake_y;
    if (Screen_EffectCount[0] > 0) {
        shake_x = GetRand(SCREEN_MAXSHAKE) - SCREEN_MAXSHAKE / 2;
        shake_y = GetRand(SCREEN_MAXSHAKE) - SCREEN_MAXSHAKE / 2;
        Screen_EffectCount[0]--;
    }
    else {
        shake_x = 0;
        shake_y = 0;
    }

    //クリア時のトランジション
    System.effect_x = shake_x;
    System.effect_y = shake_y;

}

//ショットの移動計算
void calc_Effect() {
    for (int i = 0; i < EFFECT_MAX; i++) {
        switch (Effect[i].type) {
        case eEffect_Transition_A:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count > 20 && Effect[i].count < 80) {
                    Effect[i].size = (float)(Effect[i].count - 20) * 40;
                }
                //Effect[i].size = (float)sin((PI / 2) * (Effect[i].count - 30) / 60) * 500;
                if (Effect[i].count > 160) {
                    Effect[i].flag = 0;
                    Change_Scene(eScene_Result);
                }

            }
            break;
        case eEffect_Transition_A2:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count < 60) {
                    Effect[i].size = (float)sin((PI / 2) * Effect[i].count / 60) * 100;
                }
                if (Effect[i].count > 160)
                    Effect[i].flag = 0;
            }
            break;
        case eEffect_Transition_A3:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count > 100 && Effect[i].count < 160) {
                    Effect[i].size = (float)(Effect[i].count - 100) * 40;
                }
                if (Effect[i].count > 160)
                    Effect[i].flag = 0;
            }
            break;
        case eEffect_Transition_B:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count > 20 && Effect[i].count < 80) {
                    Effect[i].size = (float)(Effect[i].count - 20) * 40;
                }
                //Effect[i].size = (float)sin((PI / 2) * (Effect[i].count - 30) / 60) * 500;
                if (Effect[i].count > 160) {
                    Effect[i].flag = 0;
                    Change_Scene(eScene_Result);
                }
                    
            }
            break;
        case eEffect_Transition_B2:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count < 60) {
                    Effect[i].size = (float)sin((PI / 2) * Effect[i].count / 60) * 100;
                }
                if (Effect[i].count > 160)
                    Effect[i].flag = 0;
            }
            break;
        case eEffect_Transition_B3:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                if (Effect[i].count > 100 && Effect[i].count < 160) {
                    Effect[i].size = (float)(Effect[i].count - 100) * 40;
                }
                if (Effect[i].count > 160)
                    Effect[i].flag = 0;
            }
            break;
        case eEffect_MouseClick:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                Effect[i].alpha -= 12;
                Effect[i].size = (float)(sin((PI / 2) * Effect[i].count / 20) * CURSOR_EFFECT_SIZE);
                if (Effect[i].count > 20)
                    Effect[i].flag = 0;
            }
            break;
        case eEffect_Shothit:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                Effect[i].alpha -= 12;
                Effect[i].size = (float)sin((PI / 2) * Effect[i].count / 20) * BULLETHIT_EFFECT_SIZE;

                if (mouse_Lclick > 0) {
                    Effect[i].x -= PLAYER_MAXSPEED * cos(Player.angle) * Player.speed;
                    Effect[i].y += PLAYER_MAXSPEED * sin(Player.angle) * Player.speed;
                }
                if (Effect[i].count > 20)
                    Effect[i].flag = 0;
            }
            break;
        }
    }
}

//キャラクタショットに関する関数
void Effect_Main() {
    enter_Effect_click();
    calc_Screen_effect();
    calc_Effect();
}
