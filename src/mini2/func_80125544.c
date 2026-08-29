#include "ctx.h"

typedef struct Unk8016F3F8 {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0xFF];
} Unk8016F3F8;

typedef struct Unk8016E370 {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[0xA];
    u16 unk18;
    u8 pad1A[8];
    u16 unk22;
    u8 pad24[0x42];
} Unk8016E370;

typedef struct Unk80170F4C {
    u8 pad0[0xB];
    u8 unkB;
} Unk80170F4C;

extern Unk8016F3F8 D_8016F3F8[];
extern Unk8016E370 D_8016E370[];
extern s32 D_8016F3D4;
extern Unk80170F4C *D_80170F4C;

extern void func_8012418C(s32, s32);

void func_80125544(u8 arg0) {
    Unk8016F3F8 *p;
    Unk8016E370 *e;
    u32 i;
    u32 j;

    p = D_8016F3F8;
    p += arg0;
    D_80170F4C->unkB = *(u8 *)(p->unkC + D_8016F3D4 + 2);
    if (*(u8 *)(p->unkC + D_8016F3D4 + 2) == 0) {
        for (i = 0; (i & 0xFF) < 0x18; i++) {
            j = i & 0xFF;
            e = &D_8016E370[j];
            if (e->unk4 == (p->unk0 & 0xF) && e->unk22 == p->unk20 &&
                e->unk6 == arg0 && e->unkC != 0) {
                if (D_80170F4C->unkB == 0) {
                    func_8012418C(arg0, j);
                    e->unk8 = 1;
                } else {
                    e->unk18 = 1;
                }
            }
        }
    }
    p->unkC += 3;
}
