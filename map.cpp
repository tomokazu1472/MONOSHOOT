#include "GV.h"

void Set_MapPos(int x, int y) {
    Map[0].mapx = x;
    Map[0].mapy = y;
}

void Map_Main() {
    Game.stage_count++;
    if (Game.stage_count % 1600 == 0) {
        Game.level++;
    }

    int spawntime;
    switch (Game.level) {
    case 1:
        spawntime = 240;
        break;
    case 2:
        spawntime = 200;
        break;
    case 3:
        spawntime = 160;
        break;
    case 4:
        spawntime = 120;
        break;
    case 5:
        spawntime = 90;
        break;
    default:
        spawntime = 60;
        break;
    }


    for (int i = 1; i < MAP_IMAGE; i++) {
        Map[i].mapx = Map[0].mapx;
        Map[i].mapy = Map[0].mapy - 1080 * i;
    }

    if (Game.stage_count % spawntime == 0) {

        double randomx, randomy;
        if (GetRand(1) == 0) {
            randomx = -Map[0].mapx + GetRand(ENEMY_SPAWN_DISTANCE);
            randomy = -Map[0].mapy + GetRand(ENEMY_SPAWN_DISTANCE);
        }
        else {
            randomx = -Map[0].mapx - GetRand(ENEMY_SPAWN_DISTANCE);
            randomy = -Map[0].mapy - GetRand(ENEMY_SPAWN_DISTANCE);
        }

        if (hypot(randomx, randomy) >= ENEMY_SPAWN_SAFEZONE) {
            randomy += ENEMY_SPAWN_SAFEZONE;
        }

        if (-randomx > -18 || -randomx < -1902) { //“–‚½‚è”»’è
            randomx = -Map[0].mapx;
        }

        if (-randomy > 1300 || -randomy < -1080) { //“–‚½‚è”»’è
            randomy = -Map[0].mapy;
        }

        enter_Enemy(0, randomx, randomy);
    }

    //CSV‚Å“G‚ÌˆÊ’uŽw’è
    /*
    for (int t = 0; t < ENEMY_ORDER_MAX; t++) {
        if (Game.stage_count == Enemy_order[t].count && Enemy_order[t].exist == 1) {
            enter_Enemy(Enemy_order[t].type, Enemy_order[t].x, Enemy_order[t].y);
        }
    }
    */
}
