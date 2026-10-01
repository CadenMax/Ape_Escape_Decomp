#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

typedef struct Obj80071180 {
    u8 unk00[0x20];
    Vec4s unk20;
    Vec4s unk28;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    u8 unk3C;
    u8 unk3D;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
} Obj80071180;

typedef struct Tbl80071180 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl80071180;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u8 D_800B213D_debrisNext;
extern Tbl80071180 D_800B2140_debrisPieces[];
extern Obj80071180 D_800BB9E0_debris[];

void Effect_SpawnDebris_80071180(Vec3s *pos, s32 arg1) {
    Vec3s scale;
    Obj80071180 *p;
    s32 groundY;
    s32 i;

    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);
    i = 0;
    p = D_800BB9E0_debris;
    do {
        p->unk3C = 3;
        p->unk3D = 0;
        p->unk30 = pos->x + D_800B2140_debrisPieces[i].unk0;
        p->unk32 = pos->y + D_800B2140_debrisPieces[i].unk2;
        p->unk34 = pos->z + D_800B2140_debrisPieces[i].unk4;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->unk36 = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk38 = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x5A;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->unk3A = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        p->unk3E = groundY;
        p->unk40 = arg1;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk28.x = (D_800AE9D0_rand1 >> 8) - 0x80;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->unk28.y = (D_800AE9D2_rand2 >> 8) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk28.z = (D_800AE9D0_rand1 >> 8) - 0x80;
        p->unk20 = p->unk28;
        scale.x = D_800B2140_debrisPieces[i].unk6;
        scale.y = D_800B2140_debrisPieces[i].unk8;
        scale.z = D_800B2140_debrisPieces[i].unkA;
        Matrix_FromScale_800147F0(&scale, p);
        D_800B213D_debrisNext = (D_800B213D_debrisNext + 1) % 12;
        i++;
        p++;
    } while (i < 6);
}
