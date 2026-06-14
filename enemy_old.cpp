#include "GV.h"
/*
//空いている敵番号を検索
int Enemy_num_search() {
    for (int i = 0; i < ENEMY_MAXSPAWN; i++) {//フラグのたって無いenemyを探す
        if (Enemy[i].flag == 0) {
            return i;//使用可能番号を返す
        }
    }
    return -1;//全部埋まっていたらエラーを返す
}

//敵の移動パターン0での移動制御
void Enemy_pattern0() {
    int i;
    for (i = 0; i < ENEMY_MAXSPAWN; i++) {
        //Enemy[i].x += 1;
        //Enemy[i].angle = (atan((Enemy[i].x - Map[0].mapx) / (Enemy[i].y - Map[0].mapy)));//向き
        //Enemy[i].x += cos(Enemy[i].angle);
        //Enemy[i].y += sin(Enemy[i].angle);
    }
}

//敵情報を登録
void Enemy_enter() {//敵の行動を登録・制御する関数
    int i, t;
    //if (boss.flag != 0)return;
    for (t = 0; t < ENEMY_ORDER_MAXSPAWN; t++) {
        if (Enemy_order[t].count == stage_count) {//現在の瞬間がオーダーの瞬間なら
            if (i = Enemy_num_search() != -1) {
                if (Enemy_order[t].exist == 1) {
                    Enemy[i].flag = 1;//フラグ
                }
                Enemy[i].count = 0;//カウンタ
                Enemy[i].pattern = Enemy_order[t].pattern;//移動パターン
                Enemy[i].angle = (atan((Enemy[i].x - Map[0].mapx) / (Enemy[i].y - Map[0].mapy)));//向き
                //DrawFormatString(0, 700, GetColor(0, 0, 0), "%d, %If", i, Enemy[i].angle);
                Enemy[i].type = Enemy_order[t].type;//敵の種類
                Enemy[i].x = Enemy_order[t].x;//座標
                Enemy[i].y = Enemy_order[t].y;
                Enemy[i].speed = Enemy_order[t].speed;//スピード
                Enemy[i].bulltime = Enemy_order[t].bulltime;//弾の発射時間
                Enemy[i].bulltype = Enemy_order[t].bulltype;//弾幕の種類
                Enemy[i].HP = Enemy_order[t].HP;//体力
                //for (j = 0; j < 6; j++)
                    //enemy[i].item_n[j] = enemy_order[t].item_n[j];//落とすアイテム
            }
        }
    }
}

//敵の行動制御
void Enemy_act() {
    int i;
    for (i = 0; i < ENEMY_MAXSPAWN; i++) {
        if (Enemy[i].flag == 1) {//その敵のフラグがオンになってたら
            Enemy_pattern0();
            Enemy[i].count++;
            //敵が画面から外れたら消す
            
            if (Enemy[i].x > 2300 || Enemy[i].x < 0)//画面から外れたら
                Enemy[i].flag = 0;
        }
    }
}
//|| Enemy[i].y > 1300 || Enemy[i].y < 0
//敵処理メイン
void Enemy_Main() {
    Enemy_enter();
    Enemy_act();
}
*/