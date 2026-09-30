#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg0;

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[4];
    u16 unk18;
    s16 unk1A[4];
    s16 unk22;
    s16 unk24[10];
} RoomObj;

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

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern Flag D_801434C0;
extern Flag D_801434C4;

extern void func_8002FCE0(SVECTOR *, void *);
extern s16 func_80088590(s32, s32);

s32 func_80140AC4(Arg0 *arg0) {
    SVECTOR sp10;
    RoomObj *obj;
    Node *node;
    s32 i;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    arg0->unk6 = 0;
    if (D_800EC410.entrance == 0) {
        D_801434C0.unk0 = -1;
        D_801434C0.unk2 = 0;
        D_801434C4.unk0 = -1;
        D_801434C4.unk2 = 0;
        obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
        arg0->unk2 = 0;
        i = 0;
        arg0->unkC = obj->unk22;
        if (arg0->unkA > 0) {
            do {
                node = &((Node *)D_800EC410.pathNodes)[obj->unk22];
                obj->unk22 = node->unkE;
                i++;
            } while (i < arg0->unkA);
        }
        D_800B4E24[obj->unkE].posX = node->unk0;
        D_800B4E24[obj->unkE].posY = node->unk2;
        D_800B4E24[obj->unkE].posZ = node->unk4;
        obj->unk0 = node->unk0;
        obj->unk2 = node->unk2;
        obj->unk4 = node->unk4;
        sp10.vx = -(node->unk6 << 12) / 36000;
        sp10.vy = -(node->unk8 << 12) / 36000;
        sp10.vz = -(node->unkA << 12) / 36000;
        func_8002FCE0(&sp10, (MATRIX *)D_800B4E24[obj->unkE].mtx);
    } else {
        arg0->unk2 = 2;
        obj->unk22 = arg0->unkC;
        D_800EC410.unk8158 = 2;
        if (D_801434C0.unk0 < 0) {
            D_801434C0.unk0 = func_80088590(0, 0x50AD);
            D_801434C0.unk2 = 1;
        }
        if (D_801434C4.unk0 < 0) {
            D_801434C4.unk0 = func_80088590(0, 0x50AE);
            D_801434C4.unk2 = 1;
        }
    }
    return 0;
}
