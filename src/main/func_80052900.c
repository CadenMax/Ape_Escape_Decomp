#include "ctx.h"

typedef struct Struct80052900Entry {
    u16 unk0;
    u16 unk2;
} Struct80052900Entry;

typedef struct Struct80052900 {
    char pad00[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[1];
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Struct80052900Entry *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xCE - 0x9A];
    u8 unkCE;
    char padCF[0xE0 - 0xCF];
    u32 unkE0;
} Struct80052900;

extern void func_80051DEC(Struct80052900 *);
extern void Obj_PlaySE_80055424(Struct80052900 *, s32);
extern void func_80051F3C(Struct80052900 *);
extern s8 D_800E78A8;

void func_80052900(Struct80052900 *arg0) {
    u8 temp_v1;

    arg0->unk82 = 0;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    if (arg0->unk81 == 0) {
        if ((arg0->unkE0 >> 21) & 1) {
            func_80051DEC(arg0);
        } else {
            Obj_PlaySE_80055424(arg0, 0x15);
            if (D_800E78A8 != 0) {
                func_80051F3C(arg0);
            }
        }
    } else {
        temp_v1 = arg0->unkCE;
        if (temp_v1 != arg0->unk7F) {
            arg0->unk7F = temp_v1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
    }
}
