#include "ctx.h"
#include "zako.h"

typedef struct UnkE78C0 {
    s16 x;                              // attach point position (starts at the zako's, refreshed by Zako_GetBonePoint)
    s16 y;
    s16 z;
    s16 unk6;
    s16 bone;                           // bone index (D_800F47F0_poseMats)
    s16 vertex;                         // vertex index, -1 = the bone origin
} UnkE78C0;

extern ZakoCtl D_800E7890_zakoCtl;
extern UnkE78C0 D_800E78C0_zakoAttachPoints[];

// Takes the next of 10 D_800E78C0_zakoAttachPoints attach-point records (count zakoCtl+0x23): position = the zako's, +8/+A = bone/vertex (for Zako_GetBonePoint); BNS store it in attach0/attach1
UnkE78C0 *Zako_AllocAttachPoint_80057160(Zako *z, s16 bone, s16 vertex) {
    UnkE78C0 *p;

    if (D_800E7890_zakoCtl.attachCount < 10) {
        p = &D_800E78C0_zakoAttachPoints[D_800E7890_zakoCtl.attachCount];
        p->bone = bone;
        p->vertex = vertex;
        p->x = (u16)z->posX;
        p->y = (u16)z->posY;
        p->z = (u16)z->posZ;
        D_800E7890_zakoCtl.attachCount++;
        return p;
    }

    return 0;
}
