#include "ctx.h"
#include "player.h"

typedef struct Unk8013D0C8 {
    /* 0x00 */ u8 unk0[0xA];
    /* 0x0A */ u16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Unk8013D0C8;

typedef struct Struct800E6E94 {
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C[0xB4];
    /* 0xE0 */ u32 unkE0;
} Struct800E6E94;

typedef struct ScratchVec {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ s16 vx;
    /* 0x12 */ s16 vy;
    /* 0x14 */ s16 vz;
} ScratchVec;

extern Player D_800EC2A0_player;
extern Struct800E6E94 D_800E6E94;
extern s32 D_80142A60_type71CamFlag;

extern void func_80030200(s16 *, s16 *);

// 062800 also has a function at 0x8013D0C8. This one belongs with ZakoAI_Type71 because it reads the D_80142A60_type71CamFlag flag that Type71 sets. It assumes the type-0x71 zako is in slot 5 (D_800E6E94).
void DextersIsland_CameraFixedXZ_8013D0C8(Unk8013D0C8 *arg0) {
    s16 sp10[3];
    Struct800E6E94 *p;
    s32 temp;
    s32 val;
    s32 base;
    s32 val2;

    p = &D_800E6E94;

    ((ScratchVec *)0x1F800000)->vx = D_800EC2A0_player.posX;
    ((ScratchVec *)0x1F800000)->vy = D_800EC2A0_player.posY;
    ((ScratchVec *)0x1F800000)->vz = D_800EC2A0_player.posZ;
    sp10[0] = D_800EC2A0_player.posX - 0x4C4;
    sp10[1] = D_800EC2A0_player.posY + 0x10D6;
    sp10[2] = D_800EC2A0_player.posZ - 0xA4F;

    func_80030200(sp10, sp10);

    arg0->unk14 = (arg0->unk14 * 7 + (arg0->unkC + (sp10[1] + 0xA3E) / 2)) / 8;

    if (((p->unkE0 >> 4) & 1) && (D_80142A60_type71CamFlag != 0)) {
        temp = arg0->unkC * 3 - 0x320;
        arg0->unkC = (temp + p->unk28) / 4;
        if (arg0->unkC < -0x1156) {
            arg0->unkC = -0x1156;
        }
        val = arg0->unk14;
        base = p->unk28;
        if (base - 0x80 < val) {
            val2 = val - 0x80;
            arg0->unk14 = (val2 + base) / 2;
        }
        if (arg0->unk14 < -0x1256) {
            arg0->unk14 = -0x1256;
        }
    } else {
        arg0->unkC = (arg0->unkC * 3 - 0x1156) / 4;
    }

    arg0->unkA = 0x4C4;
    arg0->unkE = 0xA4F;
    arg0->unk12 = arg0->unkA + (sp10[0] - 0x7C2) / 2;
    arg0->unk16 = arg0->unkE + (sp10[2] + 0x98B) / 2;
}
