#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Pair;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    Pair *unk74;
    u16 unk78;
    u8 unk7A;
    u8 unk7B;
} Obj;

void FinalGet_StepBossAnim_8013F3DC(Obj *obj) {
    obj->unk5C++;
    if (obj->unk5C == obj->unk74[obj->unk78].unk2) {
        obj->unk7A = 0;
    }
    if (obj->unk74[obj->unk78].unk2 < obj->unk5C) {
        if (obj->unk7B == 1) {
            obj->unk5C = obj->unk5C - 1;
        } else {
            obj->unk5C = obj->unk74[obj->unk78].unk0;
        }
    }
}
