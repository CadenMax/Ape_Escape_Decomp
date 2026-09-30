#include "ctx.h"

typedef struct Obj80078918 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s32 unk2C;
} Obj80078918;

typedef struct Node80078918 {
    s16 unk0;
    s16 unk2;
    Obj80078918 *unk4;
    s32 unk8;
    struct Node80078918 *unkC;
} Node80078918;

typedef struct Arg80078918 {
    s32 unk0;
    Obj80078918 *unk4;
} Arg80078918;

extern Node80078918 *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void Collision_GetCenter_80077C88(s16 arg0, Obj80078918 *arg1, s16 *arg2);
extern void Item_Collect_80078A78(s16 arg0);

s32 Item_CheckPickup_80078918(s32 arg0, Arg80078918 *item) {
    Node80078918 *node;
    Obj80078918 *obj;
    s16 *pos;
    s16 type;
    s16 t8;
    s16 t13;

    pos = (s16 *)0x1F8000F0;
    t8 = 8;
    t13 = 13;
    if (item->unk4->unk2C != 0) {
        return 0;
    }
    node = D_800B21B8_collisionHead;
    if (node != 0) {
        do {
            type = node->unk0;
            if (type == 1 || type == 2 || type == t8 || type == t13) {
                obj = node->unk4;
                Collision_GetCenter_80077C88(node->unk0, obj, pos);
                if (Vec_Length_80046638(pos[0] - item->unk4->unk0, pos[1] - item->unk4->unk4, pos[2] - item->unk4->unk8) < obj->unk20 + item->unk4->unk20) {
                    Item_Collect_80078A78(item->unk4->unk24);
                    item->unk4->unk2C = (node->unk0 << 28) | (node->unk2 & 0xFFF);
                    return 0;
                }
            }
            node = node->unkC;
        } while (node != 0);
    }
    return 0;
}
