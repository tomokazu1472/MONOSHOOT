#include "GV.h"

// 座標の計算
void Player_Calc() {

    double distance = hypot((double)(mouse_x - WINDOWSIZE_X / 2), (double)(mouse_y - WINDOWSIZE_Y / 2));
    if (distance <= PLAYER_SHIFTDIST) {
        Player.speed = distance / PLAYER_SHIFTDIST;
    }
    else {
        Player.speed = 1.0;
    }

    //ゼロ除算防止
    if (distance != 0.0) {

        if (mouse_Lclick > 0) {//マウスが押されたとき
            //マウス方向への角度を取得
            if (mouse_y < WINDOWSIZE_Y / 2) {//マウスのy座標が中心より上か下か
                Player.angle = (atan((double)(mouse_x - WINDOWSIZE_X / 2) / (double)(mouse_y - WINDOWSIZE_Y / 2))) + PI / 2;
            }
            else {
                Player.angle = (atan((double)(mouse_x - WINDOWSIZE_X / 2) / (double)(mouse_y - WINDOWSIZE_Y / 2))) + PI * 1.5;
            }

            //画面を進行方向にずらす
            if (Player.count < 20 && Player.count >= 0) {
                Player.shift_x = (sin((PI / 2) * (double)Player.count / -20)) * PLAYER_SHIFTDIST;
                Player.shift_y = (sin((PI / 2) * (double)Player.count / -20)) * PLAYER_SHIFTDIST;
                Player.count++;
            }

            //マップ上の座標を進める
            Map[0].mapx -= PLAYER_MAXSPEED * cos(Player.angle) * Player.speed;
            if (Map[0].mapx > -18 || Map[0].mapx < -1900) { //当たり判定
                Map[0].mapx += PLAYER_MAXSPEED * cos(Player.angle) * Player.speed;
            }

            Map[0].mapy += PLAYER_MAXSPEED * sin(Player.angle) * Player.speed;
            if (Map[0].mapy > 1300 || Map[0].mapy < -1100) { //当たり判定
                Map[0].mapy -= PLAYER_MAXSPEED * sin(Player.angle) * Player.speed;
            }
        }

        //画面を中心に戻す
        if (Player.count > 0 && mouse_Lclick == 0) {
            Player.shift_x = (sin((PI / 2) + (PI / 2 * (double)Player.count / -20)) - 1) * PLAYER_SHIFTDIST;
            Player.shift_y = (sin((PI / 2) + (PI / 2 * (double)Player.count / -20)) - 1) * PLAYER_SHIFTDIST;
            Player.count--;
        }
    }

    //プレイヤーの座標を動かす
    Player.x = (Player.shift_x * -cos(Player.angle)) * Player.speed + WINDOWSIZE_X / 2;
    Player.y = (Player.shift_y * sin(Player.angle)) * Player.speed + WINDOWSIZE_Y / 2;

}

void Player_status() {
    for (int i = 0; i < ENEMY_SHOT_MAX; i++) {
        if (Enemy_shot[i].flag == 1) {
            if ((fabs(Enemy_shot[i].x - Map[0].mapx) < 30) && (fabs(Enemy_shot[i].y - Map[0].mapy) < 30)) {
                
                enter_Effect(eEffect_Shothit, 0, 0);
            }
        }
    }
}

void Player_Main() {
    Player_Calc();
    //Player_status();
}
