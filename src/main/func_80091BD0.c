#include "ctx.h"

typedef struct Item80091950 {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[0x22];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Item80091950;

typedef struct Ctl80091AF8 {
    u8 pad0[6];
    u16 unk6;
    s16 unk8;
} Ctl80091AF8;

typedef struct Thing800B4E24 {
    u8 pad0[0x1C];
    void *unk1C;
} Thing800B4E24;

extern Thing800B4E24 *D_800B4E24;
extern void func_800147F0(void *arg0, void *arg1);

s32 func_80091BD0(Item80091950 *arg0, Ctl80091AF8 *arg1) {
    SVECTOR sp10;
    s16 type;
    s32 tmp;

    type = arg1->unk8;
    if (type == 0) {
        tmp = arg0->unk32 * (s16) arg1->unk6 / 4096;
        arg0->unk6 = tmp;
        sp10.vx = arg1->unk6;
        sp10.vz = 0x1000;
        sp10.vy = 0x1000;
    } else if (type == 1) {
        sp10.vy = 0x1000;
        sp10.vx = 0x1000;
        sp10.vz = arg1->unk6;
        tmp = arg0->unk36 * (s16) arg1->unk6 / 4096;
        arg0->unkA = tmp;
    } else {
        sp10.vz = 0x1000;
        sp10.vx = 0x1000;
        sp10.vy = arg1->unk6;
        tmp = arg0->unk34 * (s16) arg1->unk6 / 4096;
        arg0->unk8 = tmp;
    }
    if (arg0->unkE >= 0) {
        func_800147F0(&sp10, D_800B4E24[arg0->unkE].unk1C);
    }
    return 0;
}
