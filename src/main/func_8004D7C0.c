#include "ctx.h"

typedef struct UnkStructB8D80 {
    u8 unk0[0x20];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;
} UnkStructB8D80;

typedef struct UnkStructE53E0 {
    u8 unk0[0x158];
    u32 unk158;
    u32 unk15C;
    u32 unk160;
} UnkStructE53E0;

extern UnkStructB8D80 D_800B8D80;
extern UnkStructE53E0 D_800E53E0;
extern u8 *D_800E69F4;

extern void func_8004D714(void);
extern void func_8004D154(s32);

void func_8004D7C0(void) {
    if (D_800B8D80.unk24 != 0) {
        if (D_800B8D80.unk20 == 0) {
            if (--D_800B8D80.unk24 == 0) {
                func_8004D714();
            } else {
                func_8004D154((s32) (D_800E69F4 + D_800B8D80.unk25 * 32));
                if (D_800B8D80.unk28 != 0) {
                    D_800B8D80.unk22 = 0;
                    D_800B8D80.unk28 = 0;
                }
                D_800B8D80.unk25++;
                D_800B8D80.unk26 = D_800B8D80.unk25;
            }
        }
        if ((D_800E53E0.unk158 & D_800E53E0.unk160) & 0x8E0) {
            func_8004D714();
        }
    }
}
