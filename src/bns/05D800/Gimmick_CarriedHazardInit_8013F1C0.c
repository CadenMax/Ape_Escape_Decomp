#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013F1C0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk8013F1C0;

extern Game D_800EC410_game;
extern s32 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_CarriedHazardInit_8013F1C0(Unk8013F1C0 *self) {
    RoomObj *carrier;

    carrier = D_800EC410_game.roomObjs;
    self->unk2 = 0;
    self->unk6 = 0;
    carrier += self->unkA;
    self->unkC = carrier->x;
    self->unkE = carrier->y;
    self->unk10 = carrier->z;
    self->unk14 = Sound_PlayLooped_800879B8(1, 0xB2);
    return 0;
}
