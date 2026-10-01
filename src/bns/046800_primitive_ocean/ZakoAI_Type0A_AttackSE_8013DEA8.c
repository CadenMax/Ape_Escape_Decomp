#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    u16 unk0;
    u16 unk2;
} SubEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0A_AttackSE_8013DEA8(Zako *z) {
    s32 frame;
    s32 se;

    frame = z->animFrame - ((SubEntry *)z->animTable)[z->anim].unk0;
    if (frame == 0x14) {
        se = 0xB4;
        Obj_PlaySE_80055424(z, se);
        return;
    }
    se = 0x69;
    if (frame == 0x19) {
        Obj_PlaySE_80055424(z, se);
    }
}
