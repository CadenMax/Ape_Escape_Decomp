#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 start;                          // animTable entry start frame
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
    s16 bone;                           // bone index for Zako_GetBonePoint_80051640 (D_8013FC50_bonePoints)
    s16 vertex;                         // vertex index for Zako_GetBonePoint_80051640 (D_8013FC50_bonePoints)
} Node;

extern Node D_8013FC50_bonePoints[];

extern void VectorNormalSS(Vec3s *, Vec3s *);
extern void ZakoAI_Type6C_FireBeam_8013DC60(s16 *, Vec3s *, Zako *, s32);

void ZakoAI_Type6C_Shoot_8013E994(Zako *e) {
    Vec3s aim;
    Node *p;
    s32 dx;
    s32 dy;

    if (e->animFrame == ((Anim *)e->animTable)[e->anim].start + 0xD) {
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

            aim.x = e->dir.vx;
            aim.y = 0x578;
            aim.z = e->dir.vz;
            VectorNormalSS(&aim, &aim);
            aim.x = aim.x / 16;
            aim.y = aim.y / 16;
            aim.z = aim.z / 16;
            ZakoAI_Type6C_FireBeam_8013DC60(&e->unkBC, &aim, e, 0x8F);
            ZakoAI_Type6C_FireBeam_8013DC60(&e->scaleX, &aim, e, 0x8F);
        }
    }
}
