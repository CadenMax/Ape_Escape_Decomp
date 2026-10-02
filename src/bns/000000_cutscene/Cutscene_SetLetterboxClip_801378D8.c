#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 unk0[0x18];
    s16 drawOfsX;                       // DRAWENV.ofs[0] of draw buffer 0 (p + 0x4078 = buffer 1)
    s16 drawOfsY;                       // DRAWENV.ofs[1]: 0 for buffer 0, 0x100 for buffer 1
} UnkStruct800EC410;

extern u8 D_800EC420_gameDb[];

extern void func_8002B2A0(void *, s32, s32, s32, s32);

void Cutscene_SetLetterboxClip_801378D8(void) {
    UnkStruct800EC410 *p;

    func_8002B2A0(D_800EC420_gameDb, 0, 0x1E, 0x180, 0xC4);
    func_8002B2A0(D_800EC420_gameDb + 0x4078, 0, 0x11E, 0x180, 0xC4);
    p = (UnkStruct800EC410 *)(D_800EC420_gameDb - 0x10);
    p->drawOfsY = 0;
    p->drawOfsX = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->drawOfsX = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->drawOfsY = 0x100;
}
