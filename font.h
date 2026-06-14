/*
#define FontPathMplus ".\\font\\Mplus2-Thin.ttf"
#define FontNameMplus "M PLUS 2 Thin"

#define FontNameMSGothic "ＭＳ ゴシック"

#define DefaultFontName FontNameMSGothic
#define DefaultFontSize 20
#define DefaultFontThick 1
#define DefaultFontType DX_FONTTYPE_ANTIALIASING_EDGE

#define FontNameStrMax 256
#define FontErrStrMax 512

#define FontInstallErrCap "をインストールできません"
#define FontInstallErrTitle "フォントインストールエラー"

#define FontCreateErrCap "を作成できません"
#define FontInstallErrTitle "フォント作成エラー"

typedef struct _AddFont {
	char FontPath[FontNameStrMax];
	char FontName[FontNameStrMax];
	BOOL CanInstall = FALSE;
}AddFont;

typedef struct _Font {
	int Handle;
	int Size;
	int Thick;
	int Type;
	char Name[FontNameStrMax];
}Font;

GLOBAL AddFont addMplus;
GLOBAL Font fontDefault;
GLOBAL Font Mplus100pt;

GLOBAL BOOL Font_Ini(VOID);
GLOBAL AddFont FontInstall(const char* path, const char* name);
//GLOBAL VOID FontInstallErrMessage(const char* path);
GLOBAL Font FontCreate(const char* name, int size, int thick, int type);
//GLOBAL VOID FontCreateErrMessage(Font font);
GLOBAL VOID FontDelete(Font font);
GLOBAL VOID FontUnInst(VOID);
GLOBAL VOID Font_End(VOID);
*/