#include "ctx.h"

typedef struct MyActor {
    u8 pad0[0x24];
    u8 unk24[0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x18];
    u8 unk7E;
    u8 pad7F[0x4C];
    s8 unkCB;
} MyActor;

extern MyActor *func_8013D130(MyActor *, s32, s32);
extern void func_80056B04(MyActor *, void *, s32);
extern void func_8013D200(MyActor *, s32, s32);
extern void func_8013D000(MyActor *);

void func_8013D228(MyActor *arg0, s32 arg1) {
    s32 s3;
    s32 s2;
    MyActor *sp;

    s3 = (arg0->unk64 * -15) >> 12;
    s2 = (arg0->unk60 * 15) >> 12;
    sp = func_8013D130(arg0, arg1, 0);
    if (sp != 0) {
        func_80056B04(sp, arg0->unk24, arg0->unkCB);
        func_8013D200(sp, s3, s2);
    }
    arg0->unk7E = arg1;
    func_8013D200(arg0, -s3, -s2);
    func_8013D000(arg0);
}
