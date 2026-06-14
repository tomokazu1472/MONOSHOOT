/*
#include "GV.h"

//AddFont addMplus;
//Font fontDefault;
//Font Mplus100pt;

BOOL Font_Init(VOID) {

	addMplus = FontInstall(FontPathMplus, FontNameMplus);
	if (addMplus.CanInstall == FALSE) { return FALSE; }

	fontDefault = FontCreate(DefaultFontName, DefaultFontSize, DefaultFontThick, DefaultFontType); 
	if (fontDefault.Handle == -1) { return FALSE; }

	Mplus100pt = FontCreate(addMplus.FontName, 100, 1, DefaultFontType);
	if (Mplus100pt.Handle == -1) { return FALSE; }

	return TRUE;
}

AddFont FontInstall(const char* path, const char* name) {
	AddFont add;

	strcpy_s(add.FontPath, sizeof(add.FontPath), path);
	strcpy_s(add.FontName, sizeof(add.FontName), name);

	if (AddFontResourceEx(add.FontPath, FR_PRIVATE, NULL) == 0) {
		//FontInstallErrMessage(add.FontPath);
		add.CanInstall = FALSE;
	}
	else {
		add.CanInstall = TRUE;
	}

	return add;
}

//エラーメッセージ
VOID FontInstallErrMessage(const char* path) {
	char ErrStr[FontErrStrMax];
	for (int i = 0; i < FontErrStrMax; i++) { ErrStr[i] = '\0'; }
	sprintf_s(ErrStr, sizeof(ErrStr), "%s%s", path, FontInstallErrCap);
}


Font FontCreate(const char* name, int size, int thick, int type) {
	Font font;

	strcpy_s(font.Name, sizeof(font.Name), name);
	font.Size = size;
	font.Thick = thick;
	font.Type = type;

	if (CheckFontName(font.Name) == FALSE) {
		font.Handle = -1;
	}
	else {
		font.Handle = CreateFontToHandle(font.Name, font.Size, font.Thick, font.Type);
	}

	return font;
}

VOID FontDelete(Font font) {
	if (font.Handle != -1) {
		DeleteFontToHandle(font.Handle);
	}
	return;
}

VOID FontUnInst(AddFont add) {
	if (add.CanInstall != FALSE) {
		RemoveFontResourceEx(add.FontPath, FR_PRIVATE, NULL);
	}
}

VOID Font_End(VOID) {
	FontDelete(fontDefault);
	FontDelete(Mplus100pt);

	FontUnInst(addMplus);
	return;
}
*/
