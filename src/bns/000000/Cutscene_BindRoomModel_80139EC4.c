#include "ctx.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u16 unkE;
} Sub;

typedef struct Obj {
    Sub *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Obj;

extern void RoomModel_Bind_80015C54(Obj *);

void Cutscene_BindRoomModel_80139EC4(Obj *arg0) {
    Sub *sub;

    RoomModel_Bind_80015C54(arg0);
    sub = arg0->unk0;
    sub->unk8 = sub->unkE;
    arg0->unk18 = arg0->unk4;
}
