#include <math.h>
#include "DxLib.h"

#define PI 3.1415926535

int Key[256];
int gpUpdateKey() {
    char tmpKey[256]; // 現在のキーの入力状態を格納する
    GetHitKeyStateAll(tmpKey); // 全てのキーの入力状態を得る
    for (int i = 0; i < 256; i++) {
        if (tmpKey[i] != 0) { // i番のキーコードに対応するキーが押されていたら
            Key[i]++;     // 加算
        }
        else {              // 押されていなければ
            Key[i] = 0;   // 0にする
        }
    }
    return 0;
}

int Handle[2];
int Green = GetColor(0, 255, 0);

typedef struct {
    int x, y;       // 座標格納用変数
    char name[128]; // 項目名格納用変数
} MenuElement_t;

int x, y;
void WASD_move() {
    if (Key[KEY_INPUT_W] != 0) {
    y -= 2;
    }
    if (Key[KEY_INPUT_S] != 0) {
    y += 2;
    }
    if (Key[KEY_INPUT_D] != 0) {
    x += 2;
    }
    if (Key[KEY_INPUT_A] != 0) {
    x -= 2;
    }
}

void DrawImage(){
    DrawRotaGraph(x, y, 1.0, 0.0, Handle[1], TRUE); //画像の描画
}

void DrawXYpos() {
    DrawFormatString(x, y, Green, "座標[%d,%d]", x, y); // 文字を描画する
}


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    ChangeWindowMode(TRUE), DxLib_Init(), SetDrawScreen(DX_SCREEN_BACK); //ウィンドウモード変更と初期化と裏画面設定
    int Handle[] = { LoadSoundMem("サウンド/1up.wav"), LoadGraph("画像/キャラクタ01.png") };

    MenuElement_t MenuElement[5] = {
            {  80, 100, "ゲームスタート" }, // タグの中身の順番で格納される。xに80が、yに100が、nameに"ゲームスタート"が
            { 100, 150, "おまけ" },
            { 100, 200, "ヘルプ" },
            { 100, 250, "コンフィグ" },
            { 100, 300, "ゲーム終了" },
    };
    int SelectNum = 0;
    // while(裏画面を表画面に反映, メッセージ処理, 画面クリア)
    while (ScreenFlip() == 0 && ProcessMessage() == 0 && ClearDrawScreen() == 0 && gpUpdateKey() == 0) {

        if (Key[KEY_INPUT_DOWN] == 1) { // 下キーが押された瞬間だけ処理

            SelectNum = (SelectNum + 1) % 5; // 現在の選択項目を一つ下にずらす(ループする)

            for (int i = 0; i < 5; i++) {              // メニュー項目数である5個ループ処理
                if (i == SelectNum) {          // 今処理しているのが、選択番号と同じ要素なら
                    MenuElement[i].x = 80; // 座標を80にする
                }
                else {                       // 今処理しているのが、選択番号以外なら
                    MenuElement[i].x = 100;// 座標を100にする
                }
            }
        }

        if (Key[KEY_INPUT_UP] == 1) { // 下キーが押された瞬間だけ処理

            SelectNum = (SelectNum + 4) % 5; // 現在の選択項目を一つ下にずらす(ループする)

            for (int i = 0; i < 5; i++) {              // メニュー項目数である5個ループ処理
                if (i == SelectNum) {          // 今処理しているのが、選択番号と同じ要素なら
                    MenuElement[i].x = 80; // 座標を80にする
                }
                else {                       // 今処理しているのが、選択番号以外なら
                    MenuElement[i].x = 100;// 座標を100にする
                }
            }
        }

        for (int i = 0; i < 5; i++) { // メニュー項目を描画
            DrawFormatString(MenuElement[i].x, MenuElement[i].y, GetColor(255, 255, 255), MenuElement[i].name);
        }

        WASD_move();
        DrawImage();
        DrawXYpos();

    }

    DxLib_End(); // DXライブラリ終了処理
    return 0;
}
