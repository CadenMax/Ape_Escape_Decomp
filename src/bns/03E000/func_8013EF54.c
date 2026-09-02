#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Actor {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x44 - 0x22];
    s16 unk44;
    u8 pad46[0x5C - 0x46];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 pad83[0x88 - 0x83];
    Anim *unk88;
    u8 pad8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad90[0x96 - 0x90];
    s16 unk96;
    u8 pad98[0xE0 - 0x98];
    u32 unkE0;
} Actor;

extern void func_8013ED0C(void);
extern void func_80058154(Actor *, s16);
extern void func_8013EBBC(Actor *, s16, s16, s16);
extern void func_8013ED7C(Actor *);
extern void func_8013EE70(Actor *);
extern s32 func_8013EC28(Actor *, s32, s32);
extern void func_80051EB8(Actor *, s32);
extern void func_8005218C(Actor *);

void func_8013EF54(Actor *arg0) {
    u16 temp;

    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8013ED0C();
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (!((arg0->unkE0 >> 2) & 1)) {
        func_8013EBBC(arg0, arg0->unk1C, arg0->unk1E, arg0->unk20);
    }
    if (arg0->unk82 != 0) {
        if (arg0->unk96 > 0) {
            func_8013ED7C(arg0);
        }
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_8013EE70(arg0);
        return;
    case 2:
        temp = arg0->unk88[arg0->unk7F].unk2;
        if (arg0->unk5C == temp) {
            arg0->unk8F++;
            arg0->unk5C = temp - 1;
            if (func_8013EC28(arg0, 8, arg0->unk8F) != 0) {
                func_80051EB8(arg0, 1);
                func_8005218C(arg0);
            }
        }
        return;
    }
}
