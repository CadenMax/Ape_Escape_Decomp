#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim801418DC {
    /* 0x00 */ u8 pad0[0x06];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
} Anim801418DC;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RevealSeqUpdate_801418DC(Anim801418DC *self) {
    s16 ids[8];
    s32 num;
    s32 den;
    RoomObj *obj;

    self->unk6++;
    if (self->unk6 < self->unkA * 2) {
        if (self->unk6 >= (self->unk14 / 2) * 2) {
            ids[0] = self->unkC >> 8;
            ids[1] = (u8)self->unkC;
            ids[2] = self->unkE >> 8;
            ids[3] = (u8)self->unkE;
            ids[4] = self->unk10 >> 8;
            ids[5] = (u8)self->unk10;
            ids[6] = self->unk12 >> 8;
            ids[7] = (u8)self->unk12;
            num = self->unk6 - (self->unk14 / 2) * 2;
            den = self->unk14 * 2;
            if ((num % den) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[num / den]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
