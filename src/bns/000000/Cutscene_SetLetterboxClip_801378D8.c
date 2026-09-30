#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 unk0[0x18];
    s16 unk18;
    s16 unk1A;
} UnkStruct800EC410;

extern u8 D_800EC420_gameDb[];

extern void func_8002B2A0(void *, s32, s32, s32, s32);

void Cutscene_SetLetterboxClip_801378D8(void) {
    UnkStruct800EC410 *p;

    func_8002B2A0(D_800EC420_gameDb, 0, 0x1E, 0x180, 0xC4);
    func_8002B2A0(D_800EC420_gameDb + 0x4078, 0, 0x11E, 0x180, 0xC4);
    p = (UnkStruct800EC410 *)(D_800EC420_gameDb - 0x10);
    p->unk1A = 0;
    p->unk18 = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->unk18 = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->unk1A = 0x100;
}
