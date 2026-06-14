#include "GV.h"

//自機ショットの登録可能番号を返す
int search_avalable_num_ps() {
    for (int i = 0; i < PLAYER_SHOT_MAX; i++) {
        if (Player_shot[i].flag == 0)
            return i;
    }
    return -1;
}

//通常ショット登録
void Player_shot_pattern() {
    int i;
    if (Player.shot_count % 5 == 0) {//3カウントに1回
        if ((i = search_avalable_num_ps()) != -1) {
            Player_shot[i].flag = 1;
            Player_shot[i].count = 0;
            Player_shot[i].angle = Player.angle;
            Player_shot[i].x = Map[0].mapx;
            Player_shot[i].y = Map[0].mapy;
            PlaySoundMem(Sound[3].Handle, DX_PLAYTYPE_BACK);
        }
    }
    //se_flag[2] = 1;//発射音オン
}

void enter_shot() {
    //ショットボタンが押されていたら
    if (Keyboard::getInstance()->GetPressingCount(KEY_INPUT_SPACE) > 0) {
        Player.shot_count++;
        Player_shot_pattern();
    }
    else
        Player.shot_count = 3;
}

//ショットの移動計算
void calc_Player_shot() {
    for (int i = 0; i < PLAYER_SHOT_MAX; i++) {
        if (Player_shot[i].flag == 1) {
            Player_shot[i].x -= PLAYER_SHOT_MAXSPEED * cos(-Player_shot[i].angle);
            Player_shot[i].y -= PLAYER_SHOT_MAXSPEED * sin(-Player_shot[i].angle);
            Player_shot[i].count++;
            for (int j = 0; j < ENEMY_MAXSPAWN; j++) {
                if (Enemy[j].x - Map[0].mapx > 0 || Enemy[j].x - Map[0].mapx < 100 || Enemy[j].y - Map[0].mapy > 0 || Enemy[j].y - Map[0].mapy < 100) {
                    //Player_shot[i].flag = 0;
                }
            }

            if (Player_shot[i].x < -1902 || Player_shot[i].x > -18 ||
                Player_shot[i].y < -1080 || Player_shot[i].y > 1300) {//画面から外れたら
                Player_shot[i].flag = 0;
                enter_Effect(eEffect_Shothit, Map[0].mapx - Player_shot[i].x + Player.x, Map[0].mapy - Player_shot[i].y + Player.y);
            }
        }
    }
}

//キャラクタショットに関する関数
void Player_shot_Main() {
    calc_Player_shot();//ショットの軌道計算
    enter_shot();//ショット登録
}
