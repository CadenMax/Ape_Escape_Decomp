#include "ctx.h"
#include "zako.h"

typedef struct Arg800508D8 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ char pad10[0x6];
    /* 0x16 */ u8 unk16;
} Arg800508D8;

extern s8 D_800E7870_zakoSpawnSlots[];

extern void Zako_SetPath_800583DC(Zako *, s32);
extern void func_80050D24(Zako *, s32);
extern void Zako_InitGenerator_80057FF0(Zako *, s32, s32);

void Zako_Spawn_800508D8(Zako *arg0, Arg800508D8 *arg1, s32 arg2) {
    arg0->type = arg1->unk0;
    arg0->posX = arg1->unk2;
    arg0->posY = arg1->unk4;
    arg0->posZ = arg1->unk6;
    arg0->searchRadius = arg1->unk8;
    arg0->areaRadius = arg1->unkA;
    arg0->roomObj = arg1->unkC;
    arg0->pathLen = 0;
    arg0->flags.w &= ~8;
    if (arg1->unkE != 0xFFFF) {
        Zako_SetPath_800583DC(arg0, arg1->unkE);
    }
    func_80050D24(arg0, arg0->type);
    D_800E7870_zakoSpawnSlots[arg2] = arg0->slot;
    Zako_InitGenerator_80057FF0(arg0, arg0->type, arg0->slot);
    arg1->unk16 = 1;
    arg0->spawner = arg2;
}
