
#include "GV.h"

//自機ショットの登録可能番号を返す
int search_avalable_num_es() {
    for (int i = 0; i < ENEMY_SHOT_MAX; i++) {
        if (Enemy_shot[i].flag == 0)
            return i;
    }
    return -1;
}

//通常ショット登録
void enter_Enemy_shot(double x, double y, double angle, int type, int waittime, int halt1, int halt2) {
    int k;
    if ((k = search_avalable_num_es()) != -1) {
        if ((Game.stage_count + waittime) % halt2 < halt1 * 3 && (Game.stage_count + waittime) % halt1 == 0) {//指定カウントに1回
            Enemy_shot[k].flag = 1;
            Enemy_shot[k].count = 0;
            Enemy_shot[k].angle = angle;
            Enemy_shot[k].x = -x;
            Enemy_shot[k].y = -y;
            PlaySoundMem(Sound[4].Handle, DX_PLAYTYPE_BACK);
        }
        //se_flag[2] = 1;//発射音オン
    }
}

//ショットの移動計算
void calc_Enemy_shot() {
    for (int i = 0; i < ENEMY_SHOT_MAX; i++) {
        if (Enemy_shot[i].flag == 1) {
            Enemy_shot[i].x -= ENEMY_SHOT_MAXSPEED * cos(-Enemy_shot[i].angle);
            Enemy_shot[i].y -= ENEMY_SHOT_MAXSPEED * sin(-Enemy_shot[i].angle);
            Enemy_shot[i].count++;

            if ((fabs(Enemy_shot[i].x - Map[0].mapx) < 30) && (fabs(Enemy_shot[i].y - Map[0].mapy) < 30)) {
                PlaySoundMem(Sound[5].Handle, DX_PLAYTYPE_BACK);
                enter_Effect(eEffect_Shothit, Map[0].mapx - Enemy_shot[i].x + Player.x, Map[0].mapy - Enemy_shot[i].y + Player.y);
                enter_Effect(eEffect_ScreenShake);
                Player.HP -= 1;
                Enemy_shot[i].flag = 0;
                if (Player.HP <= 0) {
                    enter_Effect(eEffect_Transition_A, Player.x, Player.y);
                    Change_Scene(eScene_GameClear);
                }
            }

            if (Enemy_shot[i].x < -1902 || Enemy_shot[i].x > -18 ||
                Enemy_shot[i].y < -1080 || Enemy_shot[i].y > 1300) {//画面から外れたら
                Enemy_shot[i].flag = 0;
                enter_Effect(eEffect_Shothit, Map[0].mapx - Enemy_shot[i].x + Player.x, Map[0].mapy - Enemy_shot[i].y + Player.y);
            }
        }
    }
}

//キャラクタショットに関する関数
void Enemy_shot_Main() {
    calc_Enemy_shot();//ショットの軌道計算
}
