#include "ctx.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

typedef struct Entity {
    u8 pad00[0x44];
    s16 unk44;
    u8 pad46[0x50 - 0x46];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    u16 unk5C;
    s16 unk5E;
    u8 pad60[0x7F - 0x60];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    AnimRange *unk88;
    u8 pad8C[0xC9 - 0x8C];
    u8 unkC9;
    u8 padCA[0xCF - 0xCA];
    u8 unkCF;
    u8 padD0[0xE0 - 0xD0];
    u32 unkE0;
} Entity;

extern s32 D_80140BC0;

extern void func_8013DA40(void);
extern void func_80058154(Entity *, s16);
extern void func_8013D81C(Entity *);
extern void func_8013D870(Entity *);
extern void func_8013DC58(Entity *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8013D6A4(Entity *);
extern void func_80052058(Entity *, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern void func_8013D918(Entity *);

void func_8013DCA0(Entity *e) {
    s32 frame;
    s32 start;
    u8 idx;

    if (((e->unkE0 >> 3) & 1) == 0) {
        func_8013DA40();
        e->unkE0 |= 8;
    }
    func_80058154(e, e->unk44);
    if (e->unkCF == 4) {
        func_8013D81C(e);
        e->unkCF = 0;
        return;
    }
    if (D_80140BC0 == 0) {
        e->unk5E = 1;
    }
    switch (e->unk80) {
    case 1:
        func_8013D870(e);
        func_8013DC58(e);
        if ((e->unk50 >> 28) == 11) {
            e->unk80 = 3;
        }
        break;
    case 3:
        if (e->unk7F == 0) {
            e->unk5C = e->unk5C + 1;
            func_8013DC58(e);
        } else {
            start = e->unk88[e->unk7F].start;
            frame = e->unk5C;
            if (frame == start + 0x20) {
                Obj_PlaySE_80055424(e, 0xAE);
            } else if (frame == start + 0x41) {
                func_8013D6A4(e);
            }
        }
        idx = e->unk7F;
        if (e->unk5C >= e->unk88[idx].end) {
            if (idx == 0) {
                e->unk7F = 2;
                e->unk5C = e->unk88[2].start;
            } else {
                e->unk80 = 1;
                e->unk7F = 0;
                e->unk5C = e->unk88[0].start;
            }
        }
        break;
    case 4:
        if (e->unkC9 & 1) {
            func_80052058(e, 7);
        } else {
            func_80052058(e, 0x81);
        }
        func_8013DC58(e);
        if (Obj_Countdown_800558AC(e, -1) == 0) {
            func_80052058(e, 7);
            e->unk80 = 1;
        }
        break;
    }
    func_8013D918(e);
}
