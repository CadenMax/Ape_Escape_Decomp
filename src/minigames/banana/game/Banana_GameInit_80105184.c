#include "ctx.h"

typedef struct {
    u8 pad0[0x5D4];
    u8 unk5D4;
    u8 unk5D5;
    u8 unk5D6;
    u8 pad5D7;
    s16 unk5D8;
    s16 unk5DA;
    u8 unk5DC;
    u8 unk5DD;
    u8 pad5DE;
    u8 unk5DF;
    u8 pad5E0[6];
    s16 unk5E6;
    s16 unk5E8;
    u8 unk5EA;
    u8 pad5EB;
    s32 unk5EC;
} Hi;

extern void Banana_GameResetPhase_80105268(u8 *);
extern void Banana_BgInit_80101E7C(u8 *);
extern void Banana_DancerInit_80102334(void *, s32, s32);
extern void Banana_DebugTextInit_801070E4(void *, s32, s32, s32, s32);
extern void Banana_CaptionInit_80106648(void *, s32, s32, s32, s32);

void Banana_GameInit_80105184(u8 *obj) {
    Hi *h = (Hi *)(obj + 0x8000);
    h->unk5D6 = 1;
    h->unk5D8 = 0;
    h->unk5DA = 0;
    h->unk5D5 = 0;
    h->unk5DD = 0;
    h->unk5DC = 0;
    h->unk5DD = 0;
    h->unk5E6 = 0;
    h->unk5E8 = 0;
    h->unk5EC = 0;
    h->unk5EA = 0;
    Banana_GameResetPhase_80105268(obj);
    Banana_BgInit_80101E7C(obj);
    Banana_DancerInit_80102334(obj + 0x234, 0x14, 0x54);
    Banana_DancerInit_80102334(obj + 0x484, 0xF0, 0x54);
    Banana_DancerInit_80102334(obj + 0x6D4, 0x84, 0x5E);
    Banana_DebugTextInit_801070E4(obj + 0x924, 0x280, 0, 0x300, 0x1F0);
    Banana_CaptionInit_80106648(obj + 0x596C, 0xA, 0xD2, 0x2C0, 0);
    h->unk5D4 = 1;
    h->unk5DF = 0;
}
