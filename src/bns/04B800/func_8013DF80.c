#include "ctx.h"
#include "player.h"

typedef struct Obj {
    u8 pad00[0x24];
    u16 x;
    u16 unk26;
    u16 y;
    u16 unk2A;
    u16 z;
    u8 pad2E[0x9B];
    u8 unkC9;
} Obj;

extern u32 D_800EC410;
extern Player D_800EC2A0_player;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030200(s16 *, s16 *, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80059324(s16 *, Obj *, s32, s16 *);

void func_8013DF80(Obj *arg0) {
    s16 sp10[3];
    s16 sp18[3];
    s32 dz;
    u8 phase;

    phase = arg0->unkC9 % 5;
    if (phase == 0) {
        sp18[0] = (D_800EC2A0_player.posX + ((func_8002FC40((D_800EC410 << 12) / 100) * 400) / 4096)) - arg0->x;
        dz = (func_8002FB70((D_800EC410 << 12) / 100) * 400) / 4096;
        sp18[2] = (D_800EC2A0_player.posZ + dz) - arg0->z;
        sp18[1] = D_800EC2A0_player.posY - (arg0->y + 0x7D);
        func_80030200(sp18, sp18, dz);
        sp18[0] = sp18[0] / 32;
        sp18[1] = sp18[1] / 32;
        sp18[2] = sp18[2] / 32;
        sp10[0] = arg0->x + (sp18[0] * 3);
        sp10[1] = (arg0->y + (sp18[1] * 2)) - 100;
        sp10[2] = arg0->z + (sp18[2] * 3);
        Obj_PlaySE_80055424(arg0, 0x58);
        func_80059324(sp10, arg0, 1, sp18);
    } else if (phase == 2) {
        Obj_PlaySE_80055424(arg0, 0x58);
    }
}
