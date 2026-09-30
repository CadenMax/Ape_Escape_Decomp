#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg0;

extern Game D_800EC410;

extern void func_8008FD10(s16, Arg0 *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void func_80140404(s16, s16, s16, s16);
extern void func_80140454(Arg0 *, RoomObj *, s32);

s32 func_80140350(Arg0 *arg0) {
    RoomObj *temp_s0;
    s16 temp;

    temp_s0 = &D_800EC410.roomObjs[arg0->unk4];
    if ((arg0->unk2 == 0) && (temp_s0->contact >= 0)) {
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 1;
        func_80140454(arg0, temp_s0, 0x100);
        Sound_PlaySEAt_80087AF8(0x75, temp_s0);
        temp = arg0->unk10;
        func_80140404(temp_s0->model, temp, arg0->unkE, temp);
    }
    return 0;
}
