#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x20];
    u32 unk2C;
} Entry;

typedef struct {
    u8 pad0[0x84];
    u8 unk84;
    u8 pad85[0x2F];
    Entry *unkB4;
} Actor;

extern void func_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void *func_800721D0(s32);
extern s32 func_800525C0(Actor *, void *);
extern void func_8013FC78(Actor *);
extern void func_8013FCB4(Actor *);

s32 func_8013FD00(Actor *arg0) {
    SVECTOR pos;
    Entry *entry = arg0->unkB4;

    if (entry->unk2C >> 28 != 0xB) {
        return 0;
    }
    if (arg0->unk84 != 0) {
        return 0;
    }
    pos.vx = entry->unk0;
    pos.vy = entry->unk4;
    pos.vz = entry->unk8;
    func_8006B42C(&pos);
    Obj_PlaySE_80055424(arg0, 0x15);
    Obj_PlaySE_80055424(arg0, 0xB9);
    arg0->unk84 = 0x14;
    if (func_800525C0(arg0, func_800721D0((u16)entry->unk2C & 0xFFF))) {
        func_8013FC78(arg0);
        func_8013FCB4(arg0);
    }
    return 1;
}
