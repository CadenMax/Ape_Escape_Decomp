#include "ctx.h"

typedef struct UnkStruct800EC2A0 {
    u8 pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;
extern u16 D_800AE9D0;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006C264(void) {
    s32 i;
    UnkStruct800EC2A0 *p;
    s16 sp[3];

    i = 0;
    p = &D_800EC2A0_player;
    do {
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        sp[0] = (p->unk24 + ((D_800AE9D0 >> 8) & 0x7F)) - 0x40;
        sp[1] = p->unk28 - 0x80;
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        sp[2] = (p->unk2C + ((D_800AE9D0 >> 8) & 0x7F)) - 0x40;
        Effect_Spawn_80069918(0x12, sp);
        i++;
    } while (i < 10);
}
