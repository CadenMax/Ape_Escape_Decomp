#include "ctx.h"
#include "roommodel.h"

typedef struct Ent {
    s8 pad0[0xE];
    u16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} Ent;

typedef struct Global {
    s8 pad0[0x214];
    Ent *unk214;
} Global;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    s16 unk14;
} Arg;

extern RoomModel *D_800B4E24_roomModels;
extern Global D_800F4410_gameHi;

s32 Gimmick_RevealSeqInit_8014087C(Arg *arg0) {
    s16 sp[8];
    s16 i;
    s16 count;
    s16 idx;
    s16 temp;
    Ent *e;

    sp[0] = arg0->unkC >> 8;
    sp[1] = arg0->unkC & 0xFF;
    sp[2] = arg0->unkE >> 8;
    sp[3] = arg0->unkE & 0xFF;
    sp[4] = arg0->unk10 >> 8;
    sp[5] = arg0->unk10 & 0xFF;
    sp[6] = arg0->unk12 >> 8;
    sp[7] = arg0->unk12 & 0xFF;

    i = 0;
    count = 0;
    for (; i < 8; i++) {
        idx = sp[i];
        if (idx >= 0 && idx != 0xFF) {
            e = D_800F4410_gameHi.unk214 + idx;
            count++;
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
            temp = e->unkE + i;
            e->unkE = temp;
            D_800B4E24_roomModels[temp].areaMask = 0;
        }
    }
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk14 = arg0->unkA / count;
    return 0;
}
