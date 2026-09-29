#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char unk2E[0x80 - 0x2E];
    u8 unk80;
    char unk81[0xC8 - 0x81];
    u8 unkC8;
} Entity;

extern void func_8013E9E0(void);
extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_80051E54(Entity *);
extern void func_8005218C(Entity *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8006B450(s32, s32, s32);

void func_8013F850(Entity *arg0) {
    arg0->unk80 = 0xD;
    func_8013E9E0();
    Obj_Countdown_800558AC(arg0, 0x3C);
    arg0->unkC8 = 0;
    func_80051E54(arg0);
    func_8005218C(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    func_8006B450(arg0->unk24, arg0->unk28, arg0->unk2C);
}
