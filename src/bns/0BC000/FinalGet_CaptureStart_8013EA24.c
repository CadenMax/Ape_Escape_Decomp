#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s16 unkA;
} StructA;

typedef struct {
    u8 unk0[0x24];
    u8 unk24;
} StructB;

extern StructA D_80142320;
extern StructB D_80142338;

extern void Collision_Remove_80072078(u8 *);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);

void FinalGet_CaptureStart_8013EA24(void) {
    StructB *b = &D_80142338;
    StructA *a = &D_80142320;

    if (a->unk8 == 0) {
        Collision_Remove_80072078(&b->unk24);
        a->unk8 = 1;
        a->unk9 = 2;
        a->unkA = 0x10;
        Pad_Vibrate_8001418C(1, 0xC8, 3);
        Sound_PlaySE_800878D0(0x37);
        Sound_PlaySE_800878D0(0x38);
    }
}
