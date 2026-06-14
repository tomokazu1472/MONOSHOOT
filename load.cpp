#include "GV.h"

void Load() {
	color[0] = GetColor(0, 0, 0);//黒
	color[1] = GetColor(255, 255, 255);//白
	color[2] = GetColor(234, 238, 222);//背景色(アイボリー)
	color[3] = GetColor(46, 46, 46);//濃グレー(プレイヤー)
	color[4] = GetColor(152, 152, 152);//グレー(マウスポインター)
	color[5] = GetColor(240, 124, 104);//薄赤
	color[6] = GetColor(93, 174, 196);//薄水色

	Sound[0].Handle = LoadSoundMem("assets/sound/clear.wav");
	Sound[1].Handle = LoadSoundMem("assets/sound/hit1.wav");
	Sound[2].Handle = LoadSoundMem("assets/sound/crash1.wav");
	Sound[3].Handle = LoadSoundMem("assets/sound/laser1.wav");
	Sound[4].Handle = LoadSoundMem("assets/sound/shot1.wav");
	Sound[5].Handle = LoadSoundMem("assets/sound/damage.wav");
	
	Image_Player[0] = LoadGraph("assets/image/player.png");
	Image_Map[0] = LoadGraph("assets/image/background.png");
	Image_Enemy[0] = LoadGraph("assets/image/enemy.png");
	Image_etc[0] = LoadGraph("assets/image/cursor.png");
	Image_etc[1] = LoadGraph("assets/image/title.png");
	Image_etc[2] = LoadGraph("assets/image/howtoplay.png");
	Image_etc[3] = LoadGraph("assets/image/status.png");
	Image_shot[0] = LoadGraph("assets/image/bullet.png");
	Image_shot[1] = LoadGraph("assets/image/bullet.png");
	Image_Effect[1] = LoadGraph("assets/image/effect01.png");
	Image_Effect[2] = LoadGraph("assets/image/effect02.png");

	font_path = "assets/fonts/Mplus2-Thin.ttf";
	//font_path = "assets/fonts/ShipporiMincho-Regular.ttf";
	if (AddFontResourceEx(font_path, FR_PRIVATE, NULL) > 0) {
		//MessageBox(NULL, "フォントの読み込みに成功しました", "", MB_OK);
	}
	else {
		MessageBox(NULL, "フォントの読み込みに失敗しました", "", MB_OK);

	}

    font[0] = CreateFontToHandle("MS Gothic", 16, 1, DX_FONTTYPE_NORMAL);
	font[1] = CreateFontToHandle("M PLUS 2 Thin", 36, 0, DX_FONTTYPE_NORMAL);
	font[2] = CreateFontToHandle("M PLUS 2 Thin", 64, 0, DX_FONTTYPE_ANTIALIASING);
	font[3] = CreateFontToHandle("M PLUS 2 Thin", 72, 0, DX_FONTTYPE_ANTIALIASING);
	font[4] = CreateFontToHandle("M PLUS 2 Thin", 96, 0, DX_FONTTYPE_ANTIALIASING);
	//font[1] = CreateFontToHandle("Shippori Mincho", 64, 0, DX_FONTTYPE_ANTIALIASING);

}

void Load_stage_info(char filename[32]) {
	memset(Enemy_order, 0, sizeof(Enemy_order_t) * ENEMY_ORDER_MAX);
	int n, num, i, fp;
	int input[64];
	char inputc[64];

	fp = FileRead_open(filename);//ファイル読み込み
	if (fp == NULL) {
		printfDx("ファイル読み込みエラー\n");
		return;
	}
	for (i = 0; i < 2; i++)//最初の2行読み飛ばす
		while (FileRead_getc(fp) != '\n');

	n = 0, num = 0;
	while (1) {
		for (i = 0; i < 64; i++) {
			inputc[i] = input[i] = FileRead_getc(fp);//1文字取得する
			if (inputc[i] == '/') {//スラッシュがあれば
				while (FileRead_getc(fp) != '\n');//改行までループ
				i = -1;//カウンタを最初に戻して
				continue;
			}
			if (input[i] == ',' || input[i] == '\n') {//カンマか改行なら
				inputc[i] = '\0';//そこまでを文字列として
				break;
			}
			if (input[i] == EOF) {//ファイルの終わりなら
				goto EXFILE;//終了
			}
		}
		switch (num) {
		case 0:	Enemy_order[n].count = atoi(inputc); break;
		case 1:	Enemy_order[n].pattern = atoi(inputc); break;
		case 2:	Enemy_order[n].type = atoi(inputc); break;
		case 3:	Enemy_order[n].x = atof(inputc); break;
		case 4:	Enemy_order[n].y = atof(inputc); break;
		case 5:	Enemy_order[n].speed = atof(inputc); break;
		case 6:	Enemy_order[n].bulltime = atoi(inputc); break;
		case 7:	Enemy_order[n].bulltype = atoi(inputc); break;
		case 8:	Enemy_order[n].HP = atoi(inputc); break;
		case 9:	Enemy_order[n].exist = atoi(inputc); break;
		}
		num++;
		if (num == 10) {
			num = 0;
			n++;
		}
	}
EXFILE:
	FileRead_close(fp);
}

void Unload() {
	if (RemoveFontResourceEx(font_path, FR_PRIVATE, NULL)) {
		//MessageBox(NULL, "フォントの削除に成功しました", "", MB_OK);
	}
	else {
		MessageBox(NULL, "フォントの削除に失敗しました", "", MB_OK);
	}
	InitGraph();
	InitSoundMem();
	InitFontToHandle();
}


