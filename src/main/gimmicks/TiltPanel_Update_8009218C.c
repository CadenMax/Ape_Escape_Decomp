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

s32 TiltPanel_Update_8009218C(StructArg *panel) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 weight;
    u16 links;
    u32 idx;
    u16 cur;
    s16 tmp;

    weight = 0;
    links = panel->unkA;
    idx = links & 0xFF;
    obj = &D_800EC410_game.roomObjs[panel->unk4];
    if (idx != 0xFF) {
        e = &D_800EC410_game.spawnEntries[idx];
        weight = (s16)e->count / 2;
    }
    idx = links >> 8;
    if (idx != 0xFF) {
        e = &D_800EC410_game.spawnEntries[idx];
        weight += (s16)e->count / 2;
    }

    switch (panel->unk2) {
    case 0:
        cur = panel->unk16;
        if (weight < panel->unk16) {
            panel->unk2 = 2;
            panel->unk16 = cur - panel->unk12;
        } else {
            panel->unk16 = weight;
            if ((s16)weight >= panel->unkE) {
                panel->unk16 = panel->unkE;
                panel->unk6 = 0;
                panel->unk2 = 1;
            }
        }
        break;
    case 1:
        panel->unk6 = panel->unk6 + 1;
        if (panel->unk14 < panel->unk6) {
            panel->unk2 = 2;
        }
        break;
    case 2:
        tmp = panel->unk16 - panel->unk12;
        panel->unk16 = tmp;
        if (tmp < weight) {
            panel->unk16 = weight;
            if (panel->unkE < (s16)weight) {
                panel->unk16 = panel->unkE;
                panel->unk6 = 0;
                panel->unk2 = 1;
            } else {
                panel->unk2 = 0;
            }
        } else if (tmp < 0) {
            panel->unk16 = 0;
            panel->unk2 = 0;
        }
        break;
    }

    if (panel->unk16 > 0) {
        if (obj->unk1C < 0) {
            obj->unk1C = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, obj->unk1C, 0x2000, (Vec16_3_8F61C *)&obj->baseX);
        }
    } else if (obj->unk1C >= 0) {
        Sound_StopSE_80088144(0x7F, obj->unk1C);
        obj->unk1C = -1;
    }

    obj->shape = TiltPanel_UpdateBox_80092404(panel, obj);
    RoomModel_RotateByDir_80091CE4(panel->unk8, panel->unkC, panel->unk16);
    return 0;
}
