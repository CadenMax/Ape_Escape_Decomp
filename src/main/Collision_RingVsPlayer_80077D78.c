#include "ctx.h"
#define ABS(x) (((x) < 0) ? -(x) : (x))

typedef struct Obj {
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
    u32 unk2C;
    u8 pad30[0x20];
    u32 unk50;
} Obj;

typedef struct Node {
    s16 unk0;
    u16 unk2;
    Obj *unk4;
    Obj *unk8;
    struct Node *unkC;
} Node;

extern Node *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Collision_GetCenter_80077C88(s16, Obj *, s16 *);
extern s32 func_80098400(void);

static inline u32 mk(u32 a, u32 b) { return a | b; }
s32 Collision_RingVsPlayer_80077D78(s32 arg0, Node *ring) {
    Node *node;
    Obj *obj;
    s16 *pos;
    s32 dist;
    s32 k;

    pos = (s16 *)0x1F8000F0;
    for (node = D_800B21B8_collisionHead; node != 0; ) {
        if (node->unk0 != 1) {
            node = node->unkC;
            continue;
        }
        if (node->unk4->unk2C == 0) goto ok;
        if ((node->unk4->unk2C >> 28) == 10) goto ok;
        node = node->unkC;
        continue;
ok:
        obj = node->unk4;
        Collision_GetCenter_80077C88(node->unk0, obj, pos);
        dist = Vec_Length_80046638(pos[0] - ring->unk4->unk0, 0, (s16)(u16)pos[2] - ring->unk4->unk8);
        if (ABS(dist - ring->unk4->unk20) < ring->unk4->unk22) {
        if (obj->unk4 - obj->unk22 - 0x40 < ring->unk4->unk4 && ring->unk4->unk4 < obj->unk4 + 0x40) {
            k = ring->unk4->unk24;
            k <<= 12;
            if (func_80098400() == 0) {
                node->unk4->unk2C = mk(k & 0xFFFF000, (ring->unk2 & 0xFFF) | 0xB0000000);
                ring->unk4->unk2C = 0x60000000;
                if (ring->unk8 != 0) {
                    ring->unk8->unk50 = 0x60000000;
                }
            } else {
                ring->unk4->unk2C = mk(k & 0xFFFF000, (node->unk2 & 0xFFF) | 0xB0000000);
            }
        }
        }
        node = node->unkC;
    }
    return 0;
}
