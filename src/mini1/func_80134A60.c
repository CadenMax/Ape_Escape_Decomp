#include "ctx.h"

typedef struct StructF3F8 {
    /* 0x00 */ u8 unk0[0x26];
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 unk28[0x9];
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ u8 unk34[0xAE];
    /* 0xE2 */ u8 unkE2;
    /* 0xE3 */ u8 unkE3;
    /* 0xE4 */ u8 unkE4[0x30];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u8 unk118[0x8];
} StructF3F8;

typedef struct StructE370 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA[0x10];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u8 unk1C[0x4A];
} StructE370;

typedef struct StructF3F4Elem {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} StructF3F4Elem;

typedef struct StructF3F4 {
    /* 0x000 */ StructF3F4Elem unk0[0x18];
    /* 0x180 */ s16 unk180[6];
    /* 0x18C */ s16 unk18C;
    /* 0x18E */ s16 unk18E;
} StructF3F4;

extern StructF3F8 D_8017EBB8[];
extern StructE370 D_8017DB30[];
extern StructF3F4 *D_8017EBB4;

extern s32 func_80132B44(void);
extern void func_8012EFB0(s32);

void func_80134A60(s16 arg0) {
    StructF3F8 *p = D_8017EBB8;
    StructE370 *e;
    u8 i;

    if (func_80132B44() != 0) {
        return;
    }
    if ((arg0 & 0x7FFF) >= 0x18) {
        return;
    }
    if (arg0 >= 0x18) {
        return;
    }
    p += arg0 & 0x7FFF;
    if (p->unk26 != 0) {
        p->unk114 = 0;
        p->unk27 = 0;
        p->unk26 = 0;
        p->unkE3 = 0;
        p->unkE2 = 0;
        p->unk31 = 0;
        p->unk33 = 0;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30[i];
        if (e->unk1A != 0 && (e->unk6 == arg0 || e->unk6 == (arg0 & 0x7FFF))) {
            if (arg0 & 0x8000) {
                D_8017EBB4->unk0[i].unk8 = 0;
                D_8017EBB4->unk0[i].unkA = 0;
                e->unk0 = 0;
            }
            e->unk8 = 1;
            if (i < 0x10) {
                D_8017EBB4->unk18C = 1 << i;
            } else {
                D_8017EBB4->unk18E = 1 << (i - 0x10);
            }
            func_8012EFB0(2);
        }
    }
}
