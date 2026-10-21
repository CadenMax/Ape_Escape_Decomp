#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x, y, z;
} Vec3s16;

typedef struct {
    u8 pad0[4];
    Vec3s16 pos;                        // x, y, z
    u8 type;                            // item type, picks the model
    u8 unkB;
    u8 padC[0xB];
    u8 timer;                           // blinks while 1..45
} Struct800BF060;

typedef struct {
    u8 pad0[4];
    s16 x;                              // x
    s16 y;                              // y
    s16 z;                              // z
    u8 padA;
    u8 rotY;                            // Y rotation, << 6 in the draw
} Struct800BF360;

extern Player D_800EC2A0_player;
extern s32 D_800EC088_fogStart;
extern Struct800BF060 D_800BF060_items[];
extern Struct800BF360 D_800BF360_risingCoin;
extern u8 D_800B2972_coinRiseTimer;
extern u8 D_800E7980_viewMatrix[];

extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s32 RotTransPers(void *, s32 *, s32 *, s32 *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Items_DrawModel_800846B0(s32, void *);
extern void Items_DrawEnvModel_800847A8(s32, void *);

void Items_Draw_8008442C(void) {
    Vec3s16 pos;
    s32 sxy;
    s32 sp1C;
    Struct800BF060 *e;
    Struct800BF360 *q;
    s32 max;
    s32 i;
    s32 depth;
    s32 n;
    s32 sx;
    s32 sy;

    max = 0x800;
    if (D_800EC088_fogStart < max) {
        max = D_800EC088_fogStart;
    }

    i = 0x1F;
    e = D_800BF060_items;
    for (; i >= 0; i--, e++) {
        if (e->type == 0) {
            continue;
        }

        if (e->timer >= 1 && e->timer <= 45 && !(e->timer & 1)) {
            continue;
        }

        SetRotMatrix(D_800E7980_viewMatrix);
        SetTransMatrix(D_800E7980_viewMatrix);
        depth = RotTransPers(&e->pos, &sxy, &sp1C, &sp1C);
        if (depth > max || depth <= 0) {
            continue;
        }

        sy = sxy;
        sx = (s16)sy;
        if (sx < -0x20 || sx > 0x1A0) {
            continue;
        }

        sy >>= 16;

        if (sy < -0x20) {
            continue;
        }

        if (sy > 0x120) {
            continue;
        }

        switch (e->type) {
        case 4:
            Items_DrawEnvModel_800847A8(0xD, e);
            break;
        case 1:
            Items_DrawModel_800846B0(0xE, e);
            break;
        case 3:
            Items_DrawEnvModel_800847A8(0xF, e);
            break;
        case 6:
            Items_DrawModel_800846B0(0x12, e);
            break;
        case 7:
            Items_DrawModel_800846B0(0x13, e);
            break;
        case 2:
            Items_DrawModel_800846B0(0x11, e);
            break;
        case 5:
            Items_DrawEnvModel_800847A8(0x10, e);
            break;
        }
    }

    if (D_800B2972_coinRiseTimer != 0) {
        q = &D_800BF360_risingCoin;
        n = D_800B2972_coinRiseTimer;
        q->rotY = n * 4;
        pos.x = D_800EC2A0_player.posX;
        pos.y = D_800EC2A0_player.posY + (s16)(n * 8 - 0x200);
        pos.z = D_800EC2A0_player.posZ;

        if ((n & 7) == 0) {
            Effect_Spawn_80069918(0x104, &pos);
        }

        q->x = pos.x;
        q->y = pos.y;
        q->z = pos.z;
        Items_DrawEnvModel_800847A8(0xD, q);
        D_800B2972_coinRiseTimer--;
    }
}
