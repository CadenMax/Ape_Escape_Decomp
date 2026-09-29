#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad1[0x6];
    s16 unk2C;
    u8 pad2[0x54];
    u8 unk82;
    u8 pad3[0x1];
    u8 unk84;
    u8 unk85;
    u8 pad4[0xE];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad5[0x3E];
    s16 unkD8;
    s8 unkDA;
    u8 pad6[0x5];
    s32 unkE0;
} Struct800522C8;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad1[0x6];
    s16 unk2C;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0_player;

extern s32 func_8002FB70(s16);
extern s32 func_8002FC40(s16);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80014824(void *, MATRIX *);
extern void Obj_TurnToward_8005687C(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4);

void func_800522C8(Struct800522C8 *arg0, void *arg1, s32 arg2, s16 arg3) {
    MATRIX sp18;

    switch (arg0->unk82) {
    case 4:
        arg0->unk94 = 0;
        arg0->unk96 = -((func_8002FB70(arg3) * (s16)arg2 * 2) >> 12);
        arg0->unk98 = -((func_8002FC40(arg3) * (s16)arg2 * 2) >> 12);
        break;
    case 5:
        arg0->unk98 = -arg2;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
        arg0->unkDA = arg3;
        arg0->unkD8 = arg2 * 8;
        break;
    }
    func_80014824(arg1, &sp18);
    func_800300D0(&sp18, (SVECTOR *)&arg0->unk94, (SVECTOR *)&arg0->unk94);
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0x1000);
    arg0->unk84 = 0x14;
    arg0->unk85 = 0;
    arg0->unkE0 = arg0->unkE0 & ~0x400;
    arg0->unkE0 = arg0->unkE0 & ~0x20;
    arg0->unkE0 = arg0->unkE0 & ~0x100000;
}
