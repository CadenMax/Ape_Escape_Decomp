#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x, y, z;
} Vec3s16;

typedef struct {
    u8 pad0[4];
    Vec3s16 unk4;
    u8 unkA;
    u8 unkB;
    u8 padC[0xB];
    u8 unk17;
} Struct800BF060;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA;
    u8 unkB;
} Struct800BF360;

extern Player D_800EC2A0_player;
extern s32 D_800EC088;
extern Struct800BF060 D_800BF060_items[];
extern Struct800BF360 D_800BF360;
extern u8 D_800B2972;
extern u8 D_800E7980_viewMatrix[];

extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern s32 func_80031350(void *, s32 *, s32 *, s32 *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Items_DrawModel_800846B0(s32, void *);
extern void Items_DrawEnvModel_800847A8(s32, void *);

void Items_Draw_8008442C(void) {
    Vec3s16 sp10;
    s32 sp18;
    s32 sp1C;
    Struct800BF060 *e;
    Struct800BF360 *q;
    s32 max;
    s32 i;
    s32 r;
    s32 n;
    s32 vx;
    s32 vy;

    max = 0x800;
    if (D_800EC088 < max) {
        max = D_800EC088;
    }
    i = 0x1F;
    e = D_800BF060_items;
    for (; i >= 0; i--, e++) {
        if (e->unkA == 0) {
            continue;
        }
        if (e->unk17 >= 1 && e->unk17 <= 45 && !(e->unk17 & 1)) {
            continue;
        }
        func_8002FB20(D_800E7980_viewMatrix);
        func_8002FB50(D_800E7980_viewMatrix);
        r = func_80031350(&e->unk4, &sp18, &sp1C, &sp1C);
        if (r > max || r <= 0) {
            continue;
        }
        vy = sp18;
        vx = (s16)vy;
        if (vx < -0x20 || vx > 0x1A0) {
            continue;
        }
        vy >>= 16;
        if (vy < -0x20) {
            continue;
        }
        if (vy > 0x120) {
            continue;
        }
        switch (e->unkA) {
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
    if (D_800B2972 != 0) {
        q = &D_800BF360;
        n = D_800B2972;
        q->unkB = n * 4;
        sp10.x = D_800EC2A0_player.posX;
        sp10.y = D_800EC2A0_player.posY + (s16)(n * 8 - 0x200);
        sp10.z = D_800EC2A0_player.posZ;
        if ((n & 7) == 0) {
            Effect_Spawn_80069918(0x104, &sp10);
        }
        q->unk4 = sp10.x;
        q->unk6 = sp10.y;
        q->unk8 = sp10.z;
        Items_DrawEnvModel_800847A8(0xD, q);
        D_800B2972--;
    }
}
