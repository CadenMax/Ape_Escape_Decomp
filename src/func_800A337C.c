#include "ctx.h"

typedef struct {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
    u8 pad28[0x9];
    u8 unk31;
    u8 pad32[0x1];
    u8 unk33;
    u8 pad34[0xAE];
    u8 unkE2;
    u8 unkE3;
    u8 padE4[0x1C];
    u8 unk100;
    u8 unk101;
    u8 pad102[0x12];
    s32 unk114;
    u8 pad118[0x8];
} StructF5B80;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u8 padA[0x10];
    u16 unk1A;
    u8 pad1C[0x4A];
} StructE08B0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct1934Entry;

typedef struct {
    Struct1934Entry entries[0x18];
    u8 pad180[0xC];
    s16 unk18C;
    s16 unk18E;
} Struct1934;

extern StructF5B80 D_800F5B80[];
extern StructE08B0 D_800E08B0[];
extern Struct1934 *D_800E1934;
extern s32 func_800A1478(void);
extern void func_8009D87C(s32);

void func_800A337C(s16 arg0) {
    StructF5B80 *p;
    StructE08B0 *e;
    u32 base;
    s32 idx;
    s32 id;
    s32 flag;
    u16 i;

    p = D_800F5B80;
    if (func_800A1478() == 0) {
        if (((s32) arg0 & 0x7FFF) < 0x18 && arg0 < 0x18) {
            p = &p[(s32) arg0 & 0x7FFF];
            if (p->unk26 != 0) {
                p->unk114 = 0;
                p->unk27 = 0;
                p->unk26 = 0;
                p->unkE3 = 0;
                p->unk101 = 0;
                p->unk100 = 0;
                p->unkE2 = 0;
                p->unk31 = 0;
                p->unk33 = 0;
            }
            i = 0;
            base = (u32) D_800E08B0;
            idx = (s32) arg0 & 0x7FFF;
            id = arg0;
            flag = id & 0x8000;
            for (; i < 0x18; i++) {
                e = (StructE08B0 *) (i * sizeof(StructE08B0) + base);
                if (e->unk1A != 0 && (e->unk6 == id || e->unk6 == idx)) {
                    if (flag != 0) {
                        D_800E1934->entries[i].unk8 = 0;
                        D_800E1934->entries[i].unkA = 0;
                        e->unk0 = 0;
                    }
                    e->unk8 = 1;
                    if (i < 0x10) {
                        D_800E1934->unk18C = 1 << i;
                    } else {
                        D_800E1934->unk18E = 1 << (i - 0x10);
                    }
                    func_8009D87C(2);
                }
            }
        }
    }
}
