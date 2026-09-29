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
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Anim;

typedef struct EntryA {
    s8 pad0[0x18];
    u16 unk18;
    s8 pad1A[0x38 - 0x1A];
} EntryA;

typedef struct EntryB {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} EntryB;

typedef struct Glob {
    s8 pad0[0x8100];
    s32 unk8100;
    s8 pad8104[0x8214 - 0x8104];
    EntryA *unk8214;
    s8 pad8218[0x8228 - 0x8218];
    EntryB *unk8228;
} Glob;

extern Glob D_800EC410;
extern s16 D_800EC2F8;
extern s16 D_800AFB04;
extern void EventCam_Start_8004D3BC(s32);
extern void func_8008FD10(s32, Anim *);
extern s16 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8007B3D4(s32);

s32 func_80142908(Anim *arg0) {
    EntryA *ent;
    EntryB *sub;
    s32 v;

    ent = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        sub = &D_800EC410.unk8228[arg0->unk8];
        v = sub->unk2;
        if (v == 1) {
            arg0->unk2 = v;
            arg0->unk6 = 0;
            D_800AFB04 = v;
            EventCam_Start_8004D3BC(0);
            func_8008FD10(arg0->unkC, arg0);
            arg0->unk16 = func_800879B8(0, 0xC0);
            D_800EC410.unk8100 = 7;
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unkA < arg0->unk6) {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
            Sound_StopSE_80088144(0xC0, arg0->unk16);
        }
        break;
    case 3:
        if (D_800EC2F8 == arg0->unk4) {
            arg0->unk2 = 4;
            arg0->unk6 = 0;
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            Sound_PlaySE_800878D0(0x9C);
            func_8007B3D4(0xB);
            D_800EC410.unk8100 = 0;
        }
        break;
    case 2:
    case 4:
        arg0->unk6++;
        if (arg0->unk6 >= arg0->unkE) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
        }
        break;
    }
    return 0;
}
