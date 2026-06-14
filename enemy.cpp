#include "GV.h"

//自機ショットの登録可能番号を返す
int search_avalable_num_Enemy() {
    for (int i = 0; i < ENEMY_MAXSPAWN; i++) {
        if (Enemy[i].flag == 0)
            return i;
    }
    return -1;
}

//通常ショット登録
void enter_Enemy(int i, double x, double y) {
    int k;
    switch (i) {
    case 0:
        if ((k = search_avalable_num_Enemy()) != -1) {
            Enemy[k].flag = 1;
            Enemy[k].count = 0;
            Enemy[k].type = i;
            Enemy[k].HP = 10;
            Enemy[k].shothalt = GetRand(150);
            Enemy[k].x = x;
            Enemy[k].y = y;
        }
        break;
    case 1:
        if ((k = search_avalable_num_Enemy()) != -1) {
            Enemy[k].flag = 1;
            Enemy[k].count = 0;
            Enemy[k].type = i;
            Enemy[k].HP = 5;
            Enemy[k].shothalt = GetRand(150);
            Enemy[k].x = x;
            Enemy[k].y = y;
        }
        break;
    }
    //se_flag[2] = 1;//発射音オン
}
/*
//クリックエフェクト登録
void enter_Enemy() {
    if (Mouse::getInstance()->getPressingCount(Mouse::LEFT_CLICK) == 1) {
        enter_Enemy(0, 100, 100);
    }
    //se_flag[2] = 1;//発射音オン
}
*/
//ショットの移動計算
void calc_Enemy() {
    for (int i = 0; i < ENEMY_MAXSPAWN; i++) {

        if (Map[0].mapy + Enemy[i].y > 0) {
            Enemy[i].shot_angle = (atan((Map[0].mapx + Enemy[i].x) / (Map[0].mapy + Enemy[i].y))) + PI / 2;
        }
        else {
            Enemy[i].shot_angle = (atan((Map[0].mapx + Enemy[i].x) / (Map[0].mapy + Enemy[i].y))) + PI * 1.5;
        }

        switch (Enemy[i].type) {
        case 0:
            if (Enemy[i].flag == 1) {
                Enemy[i].count++;
                enter_Enemy_shot(Enemy[i].x, Enemy[i].y, Enemy[i].shot_angle, 0, Enemy[i].shothalt, 10, 200);

                for (int j = 0; j < PLAYER_SHOT_MAX; j++) {
                    if (Player_shot[j].flag == 1){

                        if (fabs(Enemy[i].x + Player_shot[j].x) < 25 && fabs(Enemy[i].y + Player_shot[j].y) < 25) {
                            Player_shot[j].flag = 0;
                            Enemy[i].HP -= 2;
                            PlaySoundMem(Sound[1].Handle, DX_PLAYTYPE_BACK);

                            if (Enemy[i].HP == 0) {
                                Enemy[i].flag = 0;
                                Game.enemy_defeat += 1; 
                                if (Game.score < 2147483647) {
                                    Game.score += 100 * Game.level;
                                }
                                enter_Effect(eEffect_ScreenShake);
                                PlaySoundMem(Sound[2].Handle, DX_PLAYTYPE_BACK);

                                if (Game.enemy_defeat >= 200) {
                                    enter_Effect(eEffect_Transition_A, Map[0].mapx + Enemy[i].x + Player.x, Map[0].mapy + Enemy[i].y + Player.y);
                                    Change_Scene(eScene_GameClear);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 1:
            if (Effect[i].flag == 1) {
                Effect[i].count++;
                Effect[i].alpha -= 12;
                Effect[i].size = (float)sin((PI / 2) * Effect[i].count / 20) * BULLETHIT_EFFECT_SIZE;
                if (Effect[i].count > 20)
                    Effect[i].flag = 0;
            }
            break;
        }
    }
}

//キャラクタショットに関する関数
void Enemy_Main() {
    calc_Enemy();//ショットの軌道計算
}
