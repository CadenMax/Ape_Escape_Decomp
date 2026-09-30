#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u16 unkE;
    s16 unk10;
} UnkArg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 func_8014090C(UnkArg *arg0) {
    RoomObj *sp;

    sp = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        arg0->unk6 = arg0->unk6 + arg0->unkA;
        if ((s16) arg0->unk6 > 0x1000) {
            arg0->unk6 = 0;
            arg0->unk2 = 1;
        } else {
            sp->sizeY = sp->unk34 - (((s16) sp->unk34 * (s16) arg0->unk6) / 0x1000);
            if (sp->model >= 0) {
                D_800B4E24[sp->model].unk18 = arg0->unk6;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unkC < (s16) arg0->unk6) {
            arg0->unk6 = 0x1000;
            arg0->unk2 = 2;
            Sound_PlaySEAt_80087AF8(0xB4, sp);
        }
        sp->sizeY = 0;
        if (sp->model >= 0) {
            D_800B4E24[sp->model].unk18 = 0x1000;
        }
        break;
    case 2:
        arg0->unk6 = arg0->unk6 - arg0->unkE;
        if ((s16) arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->unk2 = 3;
        } else {
            sp->sizeY = sp->unk34 - (((s16) sp->unk34 * (s16) arg0->unk6) / 0x1000);
            if (sp->model >= 0) {
                D_800B4E24[sp->model].unk18 = arg0->unk6;
            }
        }
        break;
    case 3:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk10 < (s16) arg0->unk6) {
            arg0->unk6 = 0;
            arg0->unk2 = 0;
            Sound_PlaySEAt_80087AF8(0xB5, sp);
        }
        sp->sizeY = sp->unk34;
        if (sp->model >= 0) {
            D_800B4E24[sp->model].unk18 = 0;
        }
        break;
    case 4:
        break;
    }
    return 0;
}
