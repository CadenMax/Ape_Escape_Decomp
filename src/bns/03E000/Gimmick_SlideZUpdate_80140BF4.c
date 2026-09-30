#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_SlideZUpdate_80140BF4(SpawnEntry *arg0) {
    RoomObj *sp;
    s16 temp;

    sp = &D_800EC410.roomObjs[arg0->roomObj];
    if (arg0->state == 1) {
        arg0->unk6 += (sp->sizeZ * 2) / arg0->unkC;
        if ((s16) arg0->unk6 > sp->sizeZ * 2) {
            arg0->unk6 = sp->sizeZ * 2;
            arg0->state = 2;
            Sound_PlaySE_800878D0(0x80);
        }
        temp = sp->baseZ + arg0->unk6;
        sp->z = temp;
        if (sp->model >= 0) {
            D_800B4E24[sp->model].posZ = temp;
        }
    }
    return 0;
}
