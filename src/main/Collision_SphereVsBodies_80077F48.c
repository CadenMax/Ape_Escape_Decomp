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
    u16 unk0;
    s16 unk2;
    Obj80078918 *unk4;
    s32 unk8;
    struct Node80078918 *unkC;
} Node80078918;

typedef struct Arg80078918 {
    s16 unk0;
    u16 unk2;
    Obj80078918 *unk4;
} Arg80078918;

extern Node80078918 *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Collision_GetCenter_80077C88(s16 type, Obj80078918 *src, s16 *dst);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline u32 mk(u32 a, u32 b) { return a | b; }

s32 Collision_SphereVsBodies_80077F48(s32 arg0, Arg80078918 *body) {
    Node80078918 *node;
    Obj80078918 *obj;
    s16 *pos;
    s32 r;

    pos = (s16 *)0x1F8000F0;
    node = D_800B21B8_collisionHead;
    if (node != 0) do {
        if ((u16)(node->unk0 - 3) >= 3) {
            node = node->unkC;
            continue;
        }
        if (node->unk4->unk2C == 0) goto ok;
        if (((u32)node->unk4->unk2C >> 28) == 10) goto ok;
        node = node->unkC;
        continue;
ok:
        obj = node->unk4;
        Collision_GetCenter_80077C88(node->unk0, obj, pos);
        if (Vec_Length_80046638(pos[0] - body->unk4->unk0, 0, pos[2] - body->unk4->unk8) < obj->unk20 + body->unk4->unk20) {
            r = body->unk4->unk20 + abs(obj->unk22 / 2);
            if (ABS(pos[1] - body->unk4->unk4) < r) {
                node->unk4->unk2C = mk((body->unk4->unk24 << 12) & 0xFFFF000, (body->unk2 & 0xFFF) | 0xB0000000);
                body->unk4->unk2C = 0x60000000;
            }
        }
        node = node->unkC;
    } while (node != 0);
    return 0;
}
