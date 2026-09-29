#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x94 - 0x30];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Obj;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

extern Cam D_800EC2A0_player;
extern void func_80030200(s16 *, s16 *);
extern s16 func_80056C78(Obj *, s32, s32, s32);

void func_8013DD94(Obj *arg0) {
    s16 buf[4];

    buf[0] = arg0->unk9A - D_800EC2A0_player.unk24;
    buf[1] = 0;
    buf[2] = arg0->unk9E - D_800EC2A0_player.unk2C;
    func_80030200(buf, buf);
    arg0->unk24 = D_800EC2A0_player.unk24 + (((s32)(buf[0] << 16) >> 16) >> 2);
    arg0->unk2C = D_800EC2A0_player.unk2C + (((s32)(buf[2] << 16) >> 16) >> 2);
    arg0->unk28 = func_80056C78(arg0, 0, 0, 0) - 0x400;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
}
