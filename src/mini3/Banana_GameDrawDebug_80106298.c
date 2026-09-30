#include "ctx.h"

typedef struct {
    u8 pad0[0x85D8];
    s16 unk85D8;
    s16 unk85DA;
    u8 pad85DC;
    u8 unk85DD;
    s8 unk85DE;
    u8 pad85DF[4];
    u8 unk85E3;
    u8 unk85E4;
    u8 pad85E5;
    s16 unk85E6;
    s16 unk85E8;
    u8 unk85EA;
    s8 unk85EB;
} Obj;

extern void func_80107910(char *, char *, ...);
extern void Banana_DebugTextPrint_80107338(void *, s32, s32, s32, char *, s32);
extern char D_801000DC[];
extern char D_801000E8[];
extern char D_801000F4[];
extern char D_80100100[];
extern char D_8010010C[];
extern char D_80100118[];
extern char D_80100124[];
extern char D_80100134[];
extern char D_80100140[];
extern char D_80100150[];
extern char D_80100164[];
extern char D_80118CE4[];
extern char D_80118CE8[];

void Banana_GameDrawDebug_80106298(Obj *o, s32 arg1) {
    char buf[32];

    func_80107910(buf, D_801000DC, o->unk85D8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 8, 2, buf, 0);
    func_80107910(buf, D_801000E8, o->unk85DA + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 11, 3, buf, 0);
    func_80107910(buf, D_801000F4, o->unk85EA + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 10, 4, buf, 0);
    func_80107910(buf, D_80100100, 5 - o->unk85EB);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 10, 5, buf, 0);
    func_80107910(buf, D_8010010C, o->unk85DD);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 11, 6, buf, 0);
    func_80107910(buf, D_80100118, o->unk85DE);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 9, 7, buf, 0);
    func_80107910(buf, D_80100124, (o->unk85E3 & 4) ? D_80118CE4 : D_80118CE8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 2, buf, 0);
    func_80107910(buf, D_80100134, (o->unk85E3 & 1) ? D_80118CE4 : D_80118CE8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 3, buf, 0);
    func_80107910(buf, D_80100140, (o->unk85E4 & 4) ? D_80118CE4 : D_80118CE8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 4, buf, 0);
    func_80107910(buf, D_80100134, (o->unk85E4 & 1) ? D_80118CE4 : D_80118CE8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 5, buf, 0);
    func_80107910(buf, D_80100150, o->unk85E8);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 7, buf, 0);
    func_80107910(buf, D_80100164, o->unk85E6);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 8, buf, 0);
}
