#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0xAC - 0x2E];
    s16 unkAC;
    char padAE[0xCB - 0xAE];
    s8 unkCB;
} Actor;

typedef struct Spark {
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
} Spark;

extern Spark D_801421D0_type26Shots[];

extern s32 ZakoAI_Type26_FindFreeShot_8013E128(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void Obj_PlaySE_80055424(Actor *, s32);

void ZakoAI_Type26_SpawnShot_8013E164(Actor *actor, s32 arg1, s16 arg2) {
    Spark *sp;
    s32 idx;
    s16 a;
    s16 b;

    idx = ZakoAI_Type26_FindFreeShot_8013E128();
    if (idx != -1) {
        sp = &D_801421D0_type26Shots[idx];
        a = func_8002FC40(actor->unkAC);
        b = func_8002FB70(actor->unkAC);
        sp->unk0 = actor->unk24 + ((a * arg2) >> 12);
        sp->unk2 = actor->unk28 - arg1;
        sp->unk4 = actor->unk2C + ((b * arg2) >> 12);
        sp->unk6 = a / 48;
        sp->unkA = b / 48;
        sp->unk8 = -0x28;
        sp->unkC++;
        sp->unkE = actor->unkCB;
        Obj_PlaySE_80055424(actor, 0x77);
    }
}
