#include "ctx.h"

typedef struct Unk3F8 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x11C];
} Unk3F8;

typedef struct Unk0F40 {
    u8 unk0;
    u8 unk1;
} Unk0F40;

typedef struct Unk0F44 {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
} Unk0F44;

typedef struct Unk0F4C {
    u8 pad0[0xE];
    u8 unkE;
} Unk0F4C;

extern Unk0F4C *D_80170F4C;
extern Unk0F40 *D_80170F40;
extern Unk0F44 *D_80170F44;
extern Unk3F8 D_8016F3F8[];
extern u8 *D_8016F3E0;
extern u8 D_801358CC[];

u16 func_80124368(u8 arg0, u8 arg1, u8 arg2) {
    Unk3F8 *p;
    s32 temp;
    s16 tmp;
    u16 val;

    p = D_8016F3F8;
    p += arg0;
    temp = D_80170F4C->unkE * D_80170F40->unk1 *
           D_8016F3E0[p->unk3 + 2] * D_80170F44->unkB;
    tmp = ((temp >> 14) * D_801358CC[arg2 + ((arg1 >> 1) & 0x7E)]) >> 7;
    val = tmp;
    if (D_80170F44->unkA != 0) {
        val = (tmp >> 7) | (D_80170F44->unkA << 8);
    }
    return val;
}
