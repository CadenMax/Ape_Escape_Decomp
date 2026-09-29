#include "ctx.h"

typedef struct Unk6A20 {
    u8 pad00[0x24];
    u8 unk24[0x46 - 0x24];
    u16 unk46;
    u8 pad48[0xC8 - 0x48];
    u8 unkC8;
    u8 padC9[0xE0 - 0xC9];
    u32 unkE0;
} Unk6A20;

typedef struct Unk7890 {
    u8 pad00[0x10];
    s16 unk10;
} Unk7890;

extern Unk6A20 D_800E6A20_zako[];
extern Unk7890 D_800E7890_zakoCtl;

extern s32 func_80051430(void *, s32, s32);
extern void func_80051C20(Unk6A20 *);
extern void func_80051A48(Unk6A20 *);

// For each enemy: visibility test on its position and radius (func_80051430),
// then draws it (func_80051A48); hidden ones with +0xC8 set go to func_80051C20.
void Zako_DrawAll_80051554(void) {
    Unk6A20 *p;
    s32 i;
    u32 flags;
    u32 mask;
    s16 t;

    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        mask = ~4;
        p = &D_800E6A20_zako[i];
        flags = p->unkE0 | 4;
        p->unkE0 = flags;
        if ((flags >> 4) & 1) {
            t = p->unk46;
            if (func_80051430(&p->unk24, t / 2, (flags >> 9) & 1) == 0) {
                p->unkE0 &= mask;
                if (p->unkC8 != 0) {
                    func_80051C20(p);
                    continue;
                }
            }
            func_80051A48(p);
        }
    }
}
