#include "ctx.h"
#include "roomobj.h"

extern MessageObjs D_800BBD10_messageObjs;

extern void func_800A37E0(s32) __attribute__((noreturn));
extern s16 func_8002FB70(s32);
extern s16 func_8002FC40(s32);

// Adds {type, pos, angle} to D_800BBD10_messageObjs.entries (max 4, else func_800A37E0(1)) and returns its index; only caller the gimmick handler MessageObj_Init_80091140, which skips it in timed stages (Stage_IsTimed).
s32 MessageObj_Add_8007174C(s32 type, SVECTOR *pos, s32 angle) {
    s32 count;
    MessageObjEntry *entry;

    count = D_800BBD10_messageObjs.count;
    if (count == 4) {
        func_800A37E0(1);
    }
    entry = &D_800BBD10_messageObjs.entries[count];
    entry->type = type;
    entry->angle = angle;
    entry->pos = *pos;
    entry->timer = 0;
    entry->state = 0;
    entry->dir.vx = func_8002FB70(angle);
    entry->dir.vy = 0;
    entry->dir.vz = func_8002FC40(angle);
    entry->pos.pad = 0;
    D_800BBD10_messageObjs.count = count + 1;
    return count;
}
