#include "ctx.h"
#include "zako.h"

typedef struct UnkE78C0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkE78C0;

typedef struct UnkE7890 {
    u8 pad0[0x23];
    u8 count;
} UnkE7890;

extern UnkE7890 D_800E7890_zakoCtl;
extern UnkE78C0 D_800E78C0_zakoAttachPoints[];

// // Takes the next of 10 D_800E78C0_zakoAttachPoints attach-point records (count zakoCtl+0x23): position = the zako's, +8/+A = bone/vertex (for Zako_GetBonePoint); BNS store it in attach0/attach1
UnkE78C0 *Zako_AllocAttachPoint_80057160(Zako *z, s16 bone, s16 vertex) {
    UnkE78C0 *p;

    if (D_800E7890_zakoCtl.count < 10) {
        p = &D_800E78C0_zakoAttachPoints[D_800E7890_zakoCtl.count];
        p->unk8 = bone;
        p->unkA = vertex;
        p->unk0 = (u16)z->posX;
        p->unk2 = (u16)z->posY;
        p->unk4 = (u16)z->posZ;
        D_800E7890_zakoCtl.count++;
        return p;
    }
    return 0;
}
