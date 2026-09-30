#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);
extern void func_80090F34(s16, s16, s16, s32);
extern s32 func_80090834(s32, RoomObj *);

s32 func_80090740(SpawnEntry *arg0) {
    RoomObj *sp;

    sp = &D_800EC410.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (func_80090834(1, sp) != 0) {
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
            arg0->state = 1;
            Sound_PlaySEAt_80087AF8(0x75, sp);
            func_80090F34(sp->model, arg0->unk10, arg0->unkE, arg0->unk10);
        }
        break;
    case 1:
        if (func_80090834(1, sp) == 0) {
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
            arg0->state = 0;
            func_80090F34(sp->model, arg0->unkE, arg0->unkE, arg0->unk10);
        }
        break;
    }
    return 0;
}
