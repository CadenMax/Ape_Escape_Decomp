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

s32 Gimmick_RevealSeqInit_8014087C(Arg *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    s16 idx;
    s16 model;
    Ent *e;

    ids[0] = self->unkC >> 8;
    ids[1] = self->unkC & 0xFF;
    ids[2] = self->unkE >> 8;
    ids[3] = self->unkE & 0xFF;
    ids[4] = self->unk10 >> 8;
    ids[5] = self->unk10 & 0xFF;
    ids[6] = self->unk12 >> 8;
    ids[7] = self->unk12 & 0xFF;

    i = 0;
    count = 0;
    for (; i < 8; i++) {
        idx = ids[i];
        if (idx >= 0 && idx != 0xFF) {
            e = D_800F4410_gameHi.unk214 + idx;
            count++;
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
            model = e->unkE + i;
            e->unkE = model;
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }
    self->unk2 = 0;
    self->unk6 = 0;
    self->unk14 = self->unkA / count;
    return 0;
}
