#include "ctx.h"

typedef struct Frame {
    s16 unk0;
    u16 unk2;
} Frame;

typedef struct Entity {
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
    Frame *unk88;
    u8 pad8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad90[0x96 - 0x90];
    s16 unk96;
    u8 pad98[0xE0 - 0x98];
    u32 unkE0;
} Entity;

extern void func_8013F5D4(void);
extern void func_80058154(Entity *, s16);
extern void func_8013F484(Entity *, s16, s16, s16);
extern void func_8013F644(Entity *);
extern void func_8013F738(Entity *);
extern s32 func_8013F4F0(Entity *, s32, s32);
extern void func_80051EB8(Entity *, s32);
extern void func_8005218C(Entity *);

void func_8013F7E0(Entity *arg0) {
    u16 temp_v1_2;

    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8013F5D4();
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (!((arg0->unkE0 >> 2) & 1)) {
        func_8013F484(arg0, arg0->unk1C, arg0->unk1E, arg0->unk20);
    }
    if (arg0->unk82 != 0) {
        if (arg0->unk96 > 0) {
            func_8013F644(arg0);
        }
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_8013F738(arg0);
        return;
    case 2:
        temp_v1_2 = arg0->unk88[arg0->unk7F].unk2;
        if (arg0->unk5C == temp_v1_2) {
            arg0->unk8F++;
            arg0->unk5C = temp_v1_2 - 1;
            if (func_8013F4F0(arg0, 8, arg0->unk8F) != 0) {
                func_80051EB8(arg0, 1);
                func_8005218C(arg0);
            }
        }
        return;
    }
}
