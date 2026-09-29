#include "ctx.h"

typedef struct Sub8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Sub8;

typedef struct Struct800B4DB0 {
    u8 pad0[0x20];
    Sub8 unk20[7];
    u16 unk58;
    u8 pad5A[0x88 - 0x5A];
} Struct800B4DB0;

typedef struct Struct800B4DC8 {
    u8 pad0[0x7C];
    u8 unk7C;
    u8 pad7D[0xD4 - 0x7D];
    s8 unkD4;
} Struct800B4DC8;

extern Struct800B4DB0 *D_800B4DB0;
extern Struct800B4DC8 *D_800B4DC8_curMonkey;

s32 func_80037088(s16 arg0) {
    Struct800B4DC8 *p;

    p = D_800B4DC8_curMonkey;
    if (p->unkD4 <= 0) {
        return D_800B4DB0[p->unk7C].unk20[arg0].unk0;
    }
    if (arg0 == 7) {
        return D_800B4DB0[p->unk7C].unk58 * 100;
    }
}
