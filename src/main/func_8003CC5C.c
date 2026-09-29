#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x248 - 0x66];
    s32 unk248;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800B4DC8 *D_800B4DB8;

extern s32 func_800349D4(s32, s32);
extern void func_80030FC0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, MATRIX *, MATRIX *);

void func_8003CC5C(s32 arg0) {
    SVECTOR sp10;
    MATRIX sp18;
    s32 ang;
    s32 diff;

    D_800B4DC8_curMonkey->unk248 |= 0x02000000;
    ang = -func_800349D4(D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C,
                         D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24);
    diff = -func_800349D4(D_800B4DC8_curMonkey->unk64, D_800B4DC8_curMonkey->unk60) - ang;
    if (abs(diff) >= arg0 + 0x2D) {
        if (diff < 0) {
            sp10.vx = 0;
            sp10.vy = arg0;
            sp10.vz = 0;
        } else {
            sp10.vx = 0;
            sp10.vy = -arg0;
            sp10.vz = 0;
        }
        func_80030FC0(&sp10, &sp18);
        func_800300D0(&sp18, (MATRIX *)((s32)D_800B4DC8_curMonkey + 0x60),
                      (MATRIX *)((s32)D_800B4DC8_curMonkey + 0x60));
    }
}
