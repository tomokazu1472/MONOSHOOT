#include "GV.h"

void Play_BGM(char filename[32], int channel) {
	if (BGM[channel].flag == 0) {
		BGM[channel].flag = 1;
		BGM[channel].channel = channel;
		BGM[channel].Handle = LoadSoundMem(filename);
		PlaySoundMem(BGM[channel].Handle, DX_PLAYTYPE_LOOP);
		ChangeVolumeSoundMem(192, BGM[channel].Handle);

	}
}

void Unload_BGM(int channel) {
	BGM[channel].flag = 0;
	StopSoundMem(BGM[channel].Handle);
	DeleteSoundMem(BGM[channel].Handle);
}