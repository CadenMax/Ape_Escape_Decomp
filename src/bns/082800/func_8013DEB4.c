#include "ctx.h"

typedef struct UnkB {
    u8 unk00[0x16];
    s16 unk16;
} UnkB;

typedef struct UnkRoot {
    u8 unk0000[0x8158];
    u16 unk8158;
    u8 unk815A[0xCE];
    UnkB *unk8228;
} UnkRoot;

typedef struct Actor {
    u8 unk00[2];
    s16 unk02;
    u8 unk04[4];
    s16 unk08;
    s16 unk0A;
} Actor;

extern UnkRoot D_800EC410;
extern void func_8004BD2C(void);

s32 func_8013DEB4(Actor *p) {
    UnkB *e;

    switch (p->unk02) {
    case 0:
        e = (UnkB *)((u8 *)D_800EC410.unk8228 + p->unk08 * 0x18);
        if (e->unk16 >= p->unk0A) {
            if (D_800EC410.unk8158 == 8) {
                p->unk02 = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            p->unk02 = 2;
            func_8004BD2C();
        }
        break;
    case 2:
        break;
    }
    return 0;
}
