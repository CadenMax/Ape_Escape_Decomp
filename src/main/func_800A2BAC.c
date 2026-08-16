#include "ctx.h"

typedef struct Struct800E1930 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800E1930;

typedef struct Struct800E1240 {
    s32 unk0;
    Struct800E1930 *unk4;
    s32 unk8;
} Struct800E1240;

typedef struct Struct800F5B80 {
    s8 unk0[0x18];
    s32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    s8 unk25;
    s8 unk26[0xBE];
    s8 unkE4;
    s8 unkE5[0x3B];
} Struct800F5B80;

extern Struct800E1240 D_800E1240[];
extern Struct800E1930 *D_800E1930;
extern Struct800F5B80 D_800F5B80[];

void func_800A2BAC(s16 arg0) {
    Struct800F5B80 *p;
    Struct800E1930 *ptr;
    u8 mode;
    s32 tmp;

    p = D_800F5B80;
    p = &p[arg0];
    ptr = D_800E1240[p->unk20].unk4;
    D_800E1930 = ptr;
    mode = p->unk24;
    if (mode == 1) {
        if (ptr->unk10 != -1) {
            tmp = D_800E1240[p->unk20].unk0;
            if (tmp == mode) {
                p->unk25 = tmp;
                p->unkE4 = 0;
            }
        }
    }
    p->unk18 = 0;
}
