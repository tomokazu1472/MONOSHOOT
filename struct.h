
//メニュー
typedef enum {
    eScene_Menu,
    eScene_Gameplay,
    eScene_StageSelect,
    eScene_GameClear,
    eScene_Result,
    eScene_Config,
    eScene_HowToPlay,
    eScene_EndProgram,
} eScene;

typedef enum {
    eEffect_ScreenShake,
    eEffect_Transition_A,
    eEffect_Transition_A2,
    eEffect_Transition_A3,
    eEffect_Transition_B,
    eEffect_Transition_B2,
    eEffect_Transition_B3,
    eEffect_MouseClick,
    eEffect_Shothit,
} eEffect;

typedef enum {
    eButton_NewGame,
    eButton_ResultToMenu,
    eButton_HowToPlay,
    eButton_HowToPlayToMenu,
    eButton_Exit,
    eButton_Max,
} eButton;

typedef enum {
    eText_NewGame,
    eText_ResultToMenu,
    eText_Result,
    eText_HowToPlay,
    eText_Score,
    eText_Scorenum,
    eText_HP,
    eText_ScoreNow,
    eText_level,
    eText_Exit,
    eText_Max,
} eText;

//System構造体
typedef struct {
    int StartTime;
    int FpsCount;
    float Fps;
    int N;
    int FPS;
    int Center_x, Center_y;
    int colorbit;
    int fullscreen;
    double effect_x, effect_y;
} System_t;

//Text構造体
typedef struct {
    int flag;
    char text[128];
    int font;
    int x, y;
    int count;
    int alpha;
    int mode;
    unsigned int color;
    double size;
} Text_t;

typedef struct {
    int flag;
    int count;
    int mode;
    int Handle;
    int looppoint;
    int volume;
} Sound_t;

typedef struct {
    int flag;
    int count;
    int mode;
    int channel;
    int Handle;
    int looppoint;
    int volume;
} BGM_t;

typedef struct {
    int stage_count;
    int enemy_defeat;
    int level;
    long int score;
} Game_t;

//Cursor構造体
typedef struct {
    int Image;
} Cursor_t;

//Player構造体
typedef struct {
    int Image;
    short int count;
    int HP;
    double shift_x, shift_y;
    double x, y;
    double angle;
    double distance;
    int shot_count;
    double speed;
} Player_t;

//Button構造体
typedef struct {
    int flag;
    int x, y;
    int count;
    int click_count;
    int alpha;
    double angle;
    double size;
} Button_t;

//敵ショット構造体
typedef struct {
    int flag, count;
    double x, y;
    double angle;
}Enemy_shot_t;

//プレイヤーショット構造体
typedef struct {
    int flag, count;
    double x, y;
    double angle;
}Player_shot_t;

//エフェクト構造体
typedef struct {
    int Image;
    int flag, count;
    int type;
    int alpha;
    int color;
    double x, y;
    double angle;
    float size;
}Effect_t;

//画面エフェクト構造体
typedef struct {
    int count;
    short int type;
}Screen_effect_t;

//Map構造体
typedef struct {
    double mapx, mapy;
    int flag;
    int Image;
} Map_t;

typedef struct {
    int Image;
    int flag;
    int type;
    int shothalt;
    double speed;
    int HP;
    int count;
    double x, y;
    double shot_angle;
} Enemy_t;

typedef struct {
    int Image;
    int flag;
    int pattern, type, bulltime, bulltype;
    double speed;
    int HP;
    int count;
    double x, y;
    double angle;
    int exist;
} Enemy_order_t;
