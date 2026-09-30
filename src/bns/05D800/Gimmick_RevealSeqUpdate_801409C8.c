#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    char pad0[6];
    u16 unk6;
    char pad8[2];
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Thing;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RevealSeqUpdate_801409C8(Thing *self) {
    s16 ids[8];
    s32 elapsed;
    s32 interval;
    RoomObj *obj;

    self->unk6 = self->unk6 + 1;
    if ((s16)self->unk6 < (s16)self->unkA * 2) {
        if ((s16)self->unk6 >= ((s16)self->unk14 / 2) * 2) {
            ids[0] = self->unkC >> 8;
            ids[1] = (u8)self->unkC;
            ids[2] = self->unkE >> 8;
            ids[3] = (u8)self->unkE;
            ids[4] = self->unk10 >> 8;
            ids[5] = (u8)self->unk10;
            ids[6] = self->unk12 >> 8;
            ids[7] = (u8)self->unk12;
            elapsed = (s16)self->unk6 - ((s16)self->unk14 / 2) * 2;
            interval = (s16)self->unk14 * 2;
            if ((elapsed % interval) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[elapsed / interval]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
