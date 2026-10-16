#include "ctx.h"
#include "finalget.h"

extern FinalGetCtl D_80142320_bossCtl;
extern FinalGetBoss D_80142338_boss;

extern void Collision_Remove_80072078(s32 *);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);

void FinalGet_CaptureStart_8013EA24(void) {
    FinalGetBoss *b = &D_80142338_boss;
    FinalGetCtl *a = &D_80142320_bossCtl;

    if (a->capture == 0) {
        Collision_Remove_80072078(&b->posX);
        a->capture = 1;
        a->captureRounds = 2;
        a->captureFrames = 0x10;
        Pad_Vibrate_8001418C(1, 0xC8, 3);
        Sound_PlaySE_800878D0(0x37);
        Sound_PlaySE_800878D0(0x38);
    }
}
