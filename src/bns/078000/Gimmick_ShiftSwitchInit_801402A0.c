#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
} Arg0;

extern Game D_800EC410_game;

extern void Gimmick_Trigger_8008FD10(s32, Arg0 *);
extern void Gimmick_SwitchSetModel_80140404(s32, s32, s32, s32);
extern void Gimmick_SwitchOffsetPos_80140454(Arg0 *, RoomObj *, s32);

s32 Gimmick_ShiftSwitchInit_801402A0(Arg0 *e) {
    RoomObj *obj;
    s32 idx;

    obj = D_800EC410_game.roomObjs + e->unk4;
    if (e->unkA == 0) {
        idx = e->unkE;
        e->unk2 = 0;
    } else {
        idx = e->unk10;
        Gimmick_Trigger_8008FD10(e->unkC, e);
        e->unk2 = 1;
    }
    Gimmick_SwitchSetModel_80140404(obj->model, idx, e->unkE, e->unk10);
    Gimmick_SwitchOffsetPos_80140454(e, obj, 0x80);
    return 0;
}
