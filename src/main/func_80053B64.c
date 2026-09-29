#include "ctx.h"

typedef struct UnkStruct80053B64 {
    char unk0[0x24];
    u16 unk24;
    char unk26[0x2C - 0x26];
    u16 unk2C;
    char unk2E[0x94 - 0x2E];
    s16 unk94;
    char unk96[2];
    s16 unk98;
} UnkStruct80053B64;

typedef struct UnkCamera {
    char unk0[0x24];
    u16 unk24;
    char unk26[0x2C - 0x26];
    u16 unk2C;
} UnkCamera;

extern UnkCamera D_800EC2A0_player;
extern void func_80030200(s16 *, s16 *);

void func_80053B64(UnkStruct80053B64 *arg0, s32 arg1) {
    s16 buf[3];

    buf[0] = D_800EC2A0_player.unk24 - arg0->unk24;
    buf[1] = 0;
    buf[2] = D_800EC2A0_player.unk2C - arg0->unk2C;
    func_80030200(buf, buf);
    arg0->unk94 = (buf[0] * arg1) >> 12;
    arg0->unk98 = (buf[2] * arg1) >> 12;
}
