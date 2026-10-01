#include "ctx.h"
#include "roommodel.h"

typedef struct Entry38 {
    char pad0[0xE];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} Entry38;

typedef struct S800F4410 {
    char pad0[0x214];
    Entry38 *unk214;
} S800F4410;

typedef struct Struct8014 {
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
} Struct8014;

extern RoomModel *D_800B4E24_roomModels;
extern S800F4410 D_800F4410_gameHi;

s32 Gimmick_RevealSeqInit_80141790(Struct8014 *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    Entry38 *e;
    s16 id;
    u16 t;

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
        id = ids[i];
        if (id >= 0 && id != 0xFF) {
            e = D_800F4410_gameHi.unk214 + id;
            count++;
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
            t = e->unkE + i;
            e->unkE = t;
            D_800B4E24_roomModels[(s16)t].areaMask = 0;
        }
    }
    self->unk2 = 0;
    self->unk6 = 0;
    self->unk14 = self->unkA / count;
    return 0;
}
