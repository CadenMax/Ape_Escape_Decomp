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

// // Takes the next of 10 D_800E78C0_zakoAttachPoints attach-point records (count zakoCtl+0x23): position = the zako's, +8/+A = arg1/arg2 (bone, vertex for Zako_GetBonePoint); BNS store it in attach0/attach1
UnkE78C0 *Zako_AllocAttachPoint_80057160(Zako *arg0, s16 arg1, s16 arg2) {
    UnkE78C0 *p;

    if (D_800E7890_zakoCtl.count < 10) {
        p = &D_800E78C0_zakoAttachPoints[D_800E7890_zakoCtl.count];
        p->unk8 = arg1;
        p->unkA = arg2;
        p->unk0 = (u16)arg0->posX;
        p->unk2 = (u16)arg0->posY;
        p->unk4 = (u16)arg0->posZ;
        D_800E7890_zakoCtl.count++;
        return p;
    }
    return 0;
}
