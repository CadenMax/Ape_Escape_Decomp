#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    Entry *unk74;
    u16 unk78;
    u8 pad7A[0xBB - 0x7A];
    u8 unkBB;
} Obj;

void TVTower_SetActorAnim_80140948(Obj *obj, s32 arg1) {
    if (obj->unk78 != arg1) {
        obj->unk78 = arg1;
        obj->unk5C = obj->unk74[arg1].unk0;
        obj->unkBB = 1;
    }
}
