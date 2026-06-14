
//ウィンドウ設定
GLOBAL void Window_Initialize(int x, int y, int fullscreen);


//初期化
GLOBAL void First_Ini();

GLOBAL void Ini();

GLOBAL void Unload();

//読み込み
GLOBAL void Load();

GLOBAL void Load_stage_info(char filename[32]);

//メニュー関連
GLOBAL void Scene_Main();

GLOBAL void Menu_Main();

GLOBAL void Create_Button(int name, int x, int x2, int y, int y2, int scene = 0);

GLOBAL void Text_Main();

GLOBAL void Change_Scene(int changescene);

//サウンド関連
GLOBAL void Play_BGM(char filename[32], int channel = 0);

GLOBAL void Unload_BGM(int channel = 0);

//Player関連
GLOBAL void Player_Main();

GLOBAL void Player_shot_Main();

//Enemy関連
GLOBAL void Enemy_Main();

GLOBAL void Enemy_shot_Main();

GLOBAL void enter_Enemy(int i, double x, double y);

GLOBAL void enter_Enemy_shot(double x, double y, double angle, int type, int waittime, int halt1, int halt2 = 0);

//Effect関連
GLOBAL void Effect_Main();

GLOBAL void enter_Effect(int i, double x = 0, double y = 0);

//Map関連
GLOBAL void Set_MapPos(int x, int y);

GLOBAL void Map_Main();

//描画
GLOBAL void Graph_Main();

GLOBAL void Graph_Gameplay();

GLOBAL void DrawStringToHandleDX(int x, int y, double sizex, double sizey, double angle, int mode, const char* string, unsigned int Color, int FontHandle);


//test
GLOBAL void Debug();