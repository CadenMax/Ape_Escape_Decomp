#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

typedef struct {
    u8 pad[0x18];
    u16 flags;
    u8 pad2[0x1E];
} Ent;

typedef struct {
    u8 pad0[0x8158];
    s16 unk8158;
    u8 pad1[0xBA];
    Ent *unk8214;
} Big;

extern Big D_800EC410;
extern Pair D_801434C8;
extern Pair D_801434C0;
extern Pair D_801434C4;
extern Pair D_800B4E70;
extern s16 D_800EC2F8;
extern s32 D_800E7940[];

extern s16 func_800879B8(s32, s32);
extern s16 func_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_801411E8(Arg0 *arg0) {
    Ent *e;
    s16 idx;
    s16 state;
    s16 t;

    idx = arg0->unk4;
    state = arg0->unk2;
    e = D_800EC410.unk8214 + idx;

    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                if (D_800EC2F8 == idx) {
                    D_800EC410.unk8158 = 2;
                    e->flags = (e->flags & 0xFFF0) | 2;
                    arg0->unk2 = 1;
                    D_801434C8.unk0 = func_800879B8(0, 0xAC);
                    D_801434C8.unk2 = 1;
                    D_801434C0.unk0 = func_80088590(0, 0x50AD);
                    D_801434C0.unk2 = 1;
                    D_801434C4.unk0 = func_80088590(0, 0x50AE);
                    D_801434C4.unk2 = 1;
                    D_800B4E70.unk0 = 0x1000;
                    D_800B4E70.unk2 = 0x1000;
                    D_800E7940[13] = 0;
                    D_800E7940[14] = 0;
                    arg0->unk6 = 0;
                }
            }
        }
    } else {
        t = arg0->unk6 + 1;
        arg0->unk6 = t;
        if (t >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8.unk0);
            D_801434C8.unk2 = 0;
            D_801434C8.unk0 = -1;
            arg0->unk2 = 2;
        }
    }
    return 0;
}
