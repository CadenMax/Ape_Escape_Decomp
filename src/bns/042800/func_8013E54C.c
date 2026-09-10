#include "ctx.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Anim;

typedef struct AnimCtx {
    u8 pad0[0x821C];
    Anim *anims;
} AnimCtx;

typedef struct Node {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0xA];
} Node;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6[3];
    s16 unkC;
    s16 unkE;
    s16 unk10[8];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A[4];
    s16 unk32;
} Obj;

extern AnimCtx D_800EC410;
extern Node *D_800B4E24;
extern s16 func_80088ACC(Obj *);

s32 func_8013E54C(Obj *arg0) {
    Anim *anim;
    Node *node;
    s16 t;
    s16 idx;
    s32 denom;
    s32 nx;
    s32 ny;
    s32 nz;

    if (arg0->unk22 < 0) {
        return 0;
    }

    anim = &D_800EC410.anims[arg0->unk22];
    t = arg0->unkC;
    denom = anim->unkC * 2;
    nx = (u16)arg0->unk24 + t * (anim->unk0 - arg0->unk24) / denom;
    ny = (u16)arg0->unk26 + t * (anim->unk2 - arg0->unk26) / denom;
    nz = (u16)arg0->unk28 + t * (anim->unk4 - arg0->unk28) / denom;
    idx = arg0->unkE;

    if (idx >= 0) {
        node = D_800B4E24;
        node[idx].unk10 = nx;
        node[arg0->unkE].unk12 = ny;
        node[arg0->unkE].unk14 = nz;
    }

    arg0->unk4 = nz;
    arg0->unk0 = nx;
    arg0->unk2 = ny;
    arg0->unk20 = func_80088ACC(arg0);
    arg0->unkC++;
    arg0->unk32++;

    if (arg0->unkC >= anim->unkC * 2) {
        arg0->unkC = 0;
        arg0->unk22 = anim->unkE;
        if (D_800EC410.anims[arg0->unk22].unkC <= 0) {
            arg0->unk24 = D_800EC410.anims[arg0->unk22].unk0;
            arg0->unk26 = D_800EC410.anims[arg0->unk22].unk2;
            arg0->unk28 = D_800EC410.anims[arg0->unk22].unk4;
            arg0->unk22 = D_800EC410.anims[arg0->unk22].unkE;
            arg0->unk32 = 0;
        } else {
            arg0->unk24 = anim->unk0;
            arg0->unk26 = anim->unk2;
            arg0->unk28 = anim->unk4;
        }
    }
    return 0;
}
