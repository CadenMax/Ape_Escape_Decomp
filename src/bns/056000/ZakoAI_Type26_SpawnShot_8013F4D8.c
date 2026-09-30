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

void ZakoAI_Type26_SpawnShot_8013F4D8(Ent *z, s32 height, s16 dist) {
    Slot *shot;
    s32 idx;
    s16 sinA;
    s16 cosA;

    idx = ZakoAI_Type26_FindFreeShot_8013F49C();
    if (idx != -1) {
        shot = &D_801412E0_type26Shots[idx];
        sinA = func_8002FC40(z->unkAC);
        cosA = func_8002FB70(z->unkAC);
        shot->unk0 = z->unk24 + ((sinA * dist) >> 12);
        shot->unk2 = z->unk28 - height;
        shot->unk4 = z->unk2C + ((cosA * dist) >> 12);
        shot->unk6 = sinA / 48;
        shot->unkA = cosA / 48;
        shot->unk8 = -0x28;
        shot->unkC = shot->unkC + 1;
        shot->unkE = (s8)z->unkCB;
        Obj_PlaySE_80055424(z, 0x77);
    }
}
