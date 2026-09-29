#include "ctx.h"

typedef struct Unk800721D0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Unk800721D0;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x22];
    union {
        u32 w;
        u16 h;
    } unk50;
    u8 pad54[0x8];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[2];
    u8 unk84;
    u8 pad85[3];
    Unk800721D0 *unk88;
} Entity;

extern Unk800721D0 *func_800721D0(s32);
extern void func_800525C0(Entity *, Unk800721D0 *);
extern void func_800573C0(Entity *, s16, s16, s16);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8013F984(Entity *);
extern void func_8013F9D4(Entity *);

s32 func_8013FA50(Entity *arg0) {
    Unk800721D0 *temp_v0;

    if ((arg0->unk50.w >> 0x1C) != 0xB) {
        return 0;
    }
    temp_v0 = func_800721D0(arg0->unk50.h & 0xFFF);
    func_800525C0(arg0, temp_v0);
    func_800573C0(arg0, (s16) (temp_v0->unk0 - arg0->unk24), (s16) (arg0->unk28 - temp_v0->unk4), (s16) (temp_v0->unk8 - arg0->unk2C));
    Obj_PlaySE_80055424(arg0, 0x60);
    if (arg0->unk81 != 0) {
        arg0->unk84 = 0x14;
        arg0->unk80 = 5;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
    } else {
        func_8013F984(arg0);
        func_8013F9D4(arg0);
    }
    return 1;
}
