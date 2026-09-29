#include "ctx.h"

typedef struct Msg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Msg;

typedef struct Obj {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x18];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ u8 pad34[0x4];
} Obj;

typedef struct Slot {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[0x14];
} Slot;

typedef struct Spr {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u8 pad18[0x8];
} Spr;

typedef struct Big {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Obj *unk8214;
    /* 0x8218 */ u8 pad8218[0x10];
    /* 0x8228 */ Slot *unk8228;
} Big;

extern Big D_800EC410;
extern Spr *D_800B4E24;
extern void Sound_PlaySEAt_80087AF8(s32);

s32 func_80141B4C(Msg *arg0) {
    Obj *obj;
    Slot *slot;
    int mode;
    int idx;
    int st;
    int e;

    obj = &D_800EC410.unk8214[arg0->unk4];
    mode = arg0->unk2;
    switch (mode) {
    case 0:
        idx = arg0->unkA;
        if (idx >= 0) {
            slot = (Slot *)((u8 *)D_800EC410.unk8228 + idx * 24);
            st = slot->unk2;
            if (st == 1) {
                e = obj->unkE;
                if (e >= 0) {
                    D_800B4E24[e].unk16 = 0xFFFF;
                }
                obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
                arg0->unk2 = st;
            }
        }
        break;
    case 1:
        if (obj->unk32 == arg0->unkE) {
            Sound_PlaySEAt_80087AF8(0x9B);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
