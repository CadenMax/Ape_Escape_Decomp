#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Node;

typedef struct {
    s16 unk0;
    s16 unk2;
} Flag;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Flag D_801434C0_rollSEA;
extern Flag D_801434C4_rollSEB;

extern void func_8002FCE0(SVECTOR *, void *);
extern s16 func_80088590(s32, s32);

s32 Gimmick_RideTripInit_80140AC4(SpawnEntry *arg0) {
    SVECTOR sp10;
    RoomObj *obj;
    Node *node;
    s32 i;

    obj = &D_800EC410_game.roomObjs[arg0->roomObj];
    arg0->unk6 = 0;
    if (D_800EC410_game.entrance == 0) {
        D_801434C0_rollSEA.unk0 = -1;
        D_801434C0_rollSEA.unk2 = 0;
        D_801434C4_rollSEB.unk0 = -1;
        D_801434C4_rollSEB.unk2 = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
        arg0->state = 0;
        i = 0;
        arg0->unkC = obj->unk22;
        if (arg0->unkA > 0) {
            do {
                node = &((Node *)D_800EC410_game.pathNodes)[obj->unk22];
                obj->unk22 = node->unkE;
                i++;
            } while (i < arg0->unkA);
        }
        D_800B4E24_roomModels[obj->model].posX = node->unk0;
        D_800B4E24_roomModels[obj->model].posY = node->unk2;
        D_800B4E24_roomModels[obj->model].posZ = node->unk4;
        obj->x = node->unk0;
        obj->y = node->unk2;
        obj->z = node->unk4;
        sp10.vx = -(node->unk6 << 12) / 36000;
        sp10.vy = -(node->unk8 << 12) / 36000;
        sp10.vz = -(node->unkA << 12) / 36000;
        func_8002FCE0(&sp10, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
    } else {
        arg0->state = 2;
        obj->unk22 = arg0->unkC;
        D_800EC410_game.playerMode = 2;
        if (D_801434C0_rollSEA.unk0 < 0) {
            D_801434C0_rollSEA.unk0 = func_80088590(0, 0x50AD);
            D_801434C0_rollSEA.unk2 = 1;
        }
        if (D_801434C4_rollSEB.unk0 < 0) {
            D_801434C4_rollSEB.unk0 = func_80088590(0, 0x50AE);
            D_801434C4_rollSEB.unk2 = 1;
        }
    }
    return 0;
}
