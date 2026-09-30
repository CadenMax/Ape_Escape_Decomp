#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3_8F61C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructArg;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Sound_SetSEPosVolume_80087C0C(s32, s16, s32, Vec16_3_8F61C *);
extern s16 TiltPanel_UpdateBox_80092404(StructArg *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s16, s16, s16);

s32 TiltPanel_Update_8009218C(StructArg *arg0) {
    RoomObj *p;
    SpawnEntry *e;
    s32 var_a2;
    u16 temp;
    u32 idx;
    u16 cur;
    s16 tmp;

    var_a2 = 0;
    temp = arg0->unkA;
    idx = temp & 0xFF;
    p = &D_800EC410_game.roomObjs[arg0->unk4];
    if (idx != 0xFF) {
        e = &D_800EC410_game.spawnEntries[idx];
        var_a2 = (s16)e->count / 2;
    }
    idx = temp >> 8;
    if (idx != 0xFF) {
        e = &D_800EC410_game.spawnEntries[idx];
        var_a2 += (s16)e->count / 2;
    }

    switch (arg0->unk2) {
    case 0:
        cur = arg0->unk16;
        if (var_a2 < arg0->unk16) {
            arg0->unk2 = 2;
            arg0->unk16 = cur - arg0->unk12;
        } else {
            arg0->unk16 = var_a2;
            if ((s16)var_a2 >= arg0->unkE) {
                arg0->unk16 = arg0->unkE;
                arg0->unk6 = 0;
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk14 < arg0->unk6) {
            arg0->unk2 = 2;
        }
        break;
    case 2:
        tmp = arg0->unk16 - arg0->unk12;
        arg0->unk16 = tmp;
        if (tmp < var_a2) {
            arg0->unk16 = var_a2;
            if (arg0->unkE < (s16)var_a2) {
                arg0->unk16 = arg0->unkE;
                arg0->unk6 = 0;
                arg0->unk2 = 1;
            } else {
                arg0->unk2 = 0;
            }
        } else if (tmp < 0) {
            arg0->unk16 = 0;
            arg0->unk2 = 0;
        }
        break;
    }

    if (arg0->unk16 > 0) {
        if (p->unk1C < 0) {
            p->unk1C = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, p->unk1C, 0x2000, (Vec16_3_8F61C *)&p->baseX);
        }
    } else if (p->unk1C >= 0) {
        Sound_StopSE_80088144(0x7F, p->unk1C);
        p->unk1C = -1;
    }

    p->shape = TiltPanel_UpdateBox_80092404(arg0, p);
    RoomModel_RotateByDir_80091CE4(arg0->unk8, arg0->unkC, arg0->unk16);
    return 0;
}
