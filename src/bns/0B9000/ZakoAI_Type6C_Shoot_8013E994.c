#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Node {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Node;

extern Node D_8013FC50_bonePoints[];

extern void func_80030200(Vec3s *, Vec3s *);
extern void ZakoAI_Type6C_FireBeam_8013DC60(s16 *, Vec3s *, Zako *, s32);

void ZakoAI_Type6C_Shoot_8013E994(Zako *e) {
    Vec3s sp10;
    Node *p;
    s32 dx;
    s32 dy;

    if (e->animFrame == ((Anim *)e->animTable)[e->anim].unk0 + 0xD) {
        if (!((e->flags.w >> 2) & 1)) {
            dx = (e->dir.vz * 55) >> 11;
            e->unkBC = D_8013FC50_bonePoints[0].x + dx;
            e->unkBE = D_8013FC50_bonePoints[0].y;
            dy = -((e->dir.vx * 55) >> 11);
            e->unkC0 = D_8013FC50_bonePoints[0].z + dy;
            p = &D_8013FC50_bonePoints[1];
            e->scaleX = p->x - dx;
            e->scaleY = p->y;
            e->scaleZ = p->z - dy;

            sp10.x = e->dir.vx;
            sp10.y = 0x578;
            sp10.z = e->dir.vz;
            func_80030200(&sp10, &sp10);
            sp10.x = sp10.x / 16;
            sp10.y = sp10.y / 16;
            sp10.z = sp10.z / 16;
            ZakoAI_Type6C_FireBeam_8013DC60(&e->unkBC, &sp10, e, 0x8F);
            ZakoAI_Type6C_FireBeam_8013DC60(&e->scaleX, &sp10, e, 0x8F);
        }
    }
}
