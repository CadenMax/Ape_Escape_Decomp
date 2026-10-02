#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3_8F61C;

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state: 0 follows the weight, 1 holds, 2 returns
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 holdTimer;                      // frames held at full tilt (state 1)
    s16 dir;                            // direction 0-7
    u16 entryPair;                      // two spawn entry indices, low/high byte (0xFF = none)
    s16 model;                          // room model index
    s16 angleMax;                       // largest tilt
    s16 unk10;
    s16 angleStep;                      // return step per frame
    s16 holdFrames;                     // frames held
    s16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir_80091CE4 angle), clamped to angleMax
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
    links = panel->entryPair;
    idx = links & 0xFF;
    obj = &D_800EC410_game.roomObjs[panel->roomObj];
    if (idx != 0xFF) {
        e = &D_800EC410_game.gimmickEntries[idx];
        weight = (s16)e->count / 2;
    }
    idx = links >> 8;
    if (idx != 0xFF) {
        e = &D_800EC410_game.gimmickEntries[idx];
        weight += (s16)e->count / 2;
    }

    switch (panel->state) {
    case 0:
        cur = panel->angle;
        if (weight < panel->angle) {
            panel->state = 2;
            panel->angle = cur - panel->angleStep;
        } else {
            panel->angle = weight;
            if ((s16)weight >= panel->angleMax) {
                panel->angle = panel->angleMax;
                panel->holdTimer = 0;
                panel->state = 1;
            }
        }
        break;
    case 1:
        panel->holdTimer = panel->holdTimer + 1;
        if (panel->holdFrames < panel->holdTimer) {
            panel->state = 2;
        }
        break;
    case 2:
        tmp = panel->angle - panel->angleStep;
        panel->angle = tmp;
        if (tmp < weight) {
            panel->angle = weight;
            if (panel->angleMax < (s16)weight) {
                panel->angle = panel->angleMax;
                panel->holdTimer = 0;
                panel->state = 1;
            } else {
                panel->state = 0;
            }
        } else if (tmp < 0) {
            panel->angle = 0;
            panel->state = 0;
        }
        break;
    }

    if (panel->angle > 0) {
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
    RoomModel_RotateByDir_80091CE4(panel->dir, panel->model, panel->angle);
    return 0;
}
