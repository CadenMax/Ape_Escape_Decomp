#include "ctx.h"

extern void Cd_PlayXA_80011F6C(void *arg0);
extern void *D_8013705C_voiceTrack;

void GameOver_PlayVoice_80136C6C(void) {
    Cd_PlayXA_80011F6C(D_8013705C_voiceTrack);
}
