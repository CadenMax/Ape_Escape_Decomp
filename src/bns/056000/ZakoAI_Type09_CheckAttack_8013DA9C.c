#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8013DA9C_Sub;

extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type09_CheckAttack_8013DA9C(Zako *arg0) {
    if (Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x300) != 0) {
        arg0->state = 5;
        if (arg0->animFrame == ((Unk8013DA9C_Sub *)arg0->animTable)[arg0->anim].unk2) {
            arg0->anim = 3;
            arg0->animFrame = ((Unk8013DA9C_Sub *)arg0->animTable)[3].unk0;
        }
        arg0->turnLeft = 0;
        Obj_PlaySE_80055424(arg0, 0xB4);
        return 1;
    }
    return 0;
}
