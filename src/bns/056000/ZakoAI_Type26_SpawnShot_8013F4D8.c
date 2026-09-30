#include "ctx.h"

typedef struct Ent {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
    u8 padAE[0xCB - 0xAE];
    u8 unkCB;
} Ent;

typedef struct Slot {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Slot;

extern Slot D_801412E0_type26Shots[];
extern s32 ZakoAI_Type26_FindFreeShot_8013F49C(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void Obj_PlaySE_80055424(Ent *, s32);

void ZakoAI_Type26_SpawnShot_8013F4D8(Ent *arg0, s32 arg1, s16 arg2) {
    Slot *sp;
    s32 idx;
    s16 sv;
    s16 cv;

    idx = ZakoAI_Type26_FindFreeShot_8013F49C();
    if (idx != -1) {
        sp = &D_801412E0_type26Shots[idx];
        sv = func_8002FC40(arg0->unkAC);
        cv = func_8002FB70(arg0->unkAC);
        sp->unk0 = arg0->unk24 + ((sv * arg2) >> 12);
        sp->unk2 = arg0->unk28 - arg1;
        sp->unk4 = arg0->unk2C + ((cv * arg2) >> 12);
        sp->unk6 = sv / 48;
        sp->unkA = cv / 48;
        sp->unk8 = -0x28;
        sp->unkC = sp->unkC + 1;
        sp->unkE = (s8)arg0->unkCB;
        Obj_PlaySE_80055424(arg0, 0x77);
    }
}
