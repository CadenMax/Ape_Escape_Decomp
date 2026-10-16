#include "ctx.h"

void CardMenu_VSyncCallback_80136D58(void) {
    Pad_ReadSticks_8001300C();
    Snd_Tick_8009BB70();
    Sound_ClearFrameSE_80088650();
    CardMenu_ThreadVSync_80141B64();
}
