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

s32 Gimmick_RevealSeqUpdate_801409C8(Thing *arg0) {
    s16 sp[8];
    s32 num;
    s32 den;
    RoomObj *e;

    arg0->unk6 = arg0->unk6 + 1;
    if ((s16)arg0->unk6 < (s16)arg0->unkA * 2) {
        if ((s16)arg0->unk6 >= ((s16)arg0->unk14 / 2) * 2) {
            sp[0] = arg0->unkC >> 8;
            sp[1] = (u8)arg0->unkC;
            sp[2] = arg0->unkE >> 8;
            sp[3] = (u8)arg0->unkE;
            sp[4] = arg0->unk10 >> 8;
            sp[5] = (u8)arg0->unk10;
            sp[6] = arg0->unk12 >> 8;
            sp[7] = (u8)arg0->unk12;
            num = (s16)arg0->unk6 - ((s16)arg0->unk14 / 2) * 2;
            den = (s16)arg0->unk14 * 2;
            if ((num % den) == 0) {
                e = &D_800EC410_game.roomObjs[sp[num / den]];
                e->flags = (e->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
