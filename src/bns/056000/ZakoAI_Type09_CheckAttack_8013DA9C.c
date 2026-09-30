#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8013DA9C_Sub;

extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type09_CheckAttack_8013DA9C(Zako *z) {
    if (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x300) != 0) {
        z->state = 5;
        if (z->animFrame == ((Unk8013DA9C_Sub *)z->animTable)[z->anim].unk2) {
            z->anim = 3;
            z->animFrame = ((Unk8013DA9C_Sub *)z->animTable)[3].unk0;
        }
        z->turnLeft = 0;
        Obj_PlaySE_80055424(z, 0xB4);
        return 1;
    }
    return 0;
}
