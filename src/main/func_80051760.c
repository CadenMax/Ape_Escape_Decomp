#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Struct7860 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
} Struct7860;

typedef struct StructElem {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u8 pad0A[0x20];
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ u8 pad30[8];
} StructElem;

typedef struct StructC410 {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ StructElem *unk8214;
} StructC410;

extern Player D_800EC2A0_player;
extern StructC410 D_800EC410;
extern Struct7860 D_800E7860;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 func_8002FC40(s32 arg0);
extern s32 func_8002FB70(s32 arg0);

void func_80051760(Zako *arg0) {
    s32 angle;
    s32 temp;

    angle = Math_AngleXZ_80046360(D_800EC2A0_player.dir.vx, D_800EC2A0_player.dir.vz);
    if (arg0->turnLeft != 0) {
        temp = angle + arg0->turnStep + 0x1000;
        angle = temp % 0x1000;
    }
    D_800EC410.unk8214[arg0->unk70].unk2A = func_8002FC40(angle);
    D_800EC410.unk8214[arg0->unk70].unk2C = 0;
    D_800EC410.unk8214[arg0->unk70].unk2E = func_8002FB70(angle);
    D_800EC410.unk8214[arg0->unk70].unk0 = D_800E7860.unk8;
    D_800EC410.unk8214[arg0->unk70].unk2 =
        D_800E7860.unkA + D_800EC410.unk8214[arg0->unk70].unk8;
    D_800EC410.unk8214[arg0->unk70].unk4 = D_800E7860.unkC;
}
