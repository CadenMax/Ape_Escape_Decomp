#include "ctx.h"

typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
} PosXYZ;

typedef struct Actor8013 {
    s32 x;      /* 0x00 */
    s32 y;      /* 0x04 */
    s32 z;      /* 0x08 */
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    SVECTOR rot; /* 0x18 */
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Actor8013;

typedef struct Unk800EC2A0 {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;
extern Actor8013 *func_80072280(s32, s32, s32, s32);
extern void Collision_Set_80071EA4(s32, Actor8013 *, s32);

s32 func_8013FC68(s16 arg0, PosXYZ *arg1, s32 arg2, s32 arg3) {
    s32 half;
    s32 zpos;
    s16 ypos;
    Actor8013 *p;
    SVECTOR rot;

    if (arg3 != 0x100 && arg0 == 0x1000) {
        half = arg3 / 8;
        zpos = arg1->z + arg2 * half;
        if ((arg1->x - 0x300) < D_800EC2A0_player.unk24 && D_800EC2A0_player.unk24 < (arg1->x + 0x300)) {
            ypos = arg1->y;
            if (D_800EC2A0_player.unk28 < (ypos + 0x40) && (ypos - 0x200) < D_800EC2A0_player.unk28 &&
                ((zpos - half) - 0x40) < D_800EC2A0_player.unk2C && D_800EC2A0_player.unk2C < (zpos + half + 0x40)) {
                rot.vx = rot.vy = 0;
                rot.vz = arg2 << 12;
                p = func_80072280(D_800EC2A0_player.unk24, ypos, zpos, half);
                if (p != 0) {
                    p->rot = rot;
                    p->x = D_800EC2A0_player.unk24;
                    p->y = D_800EC2A0_player.unk28 - 0x80;
                    p->z = D_800EC2A0_player.unk2C - (arg2 << 7);
                    p->unk20 = 0x80;
                    p->unk24 = 1;
                    p->unk26 = 0x202;
                    Collision_Set_80071EA4(6, p, 0);
                    return 0;
                }
            }
        }
    }
    return 0;
}
