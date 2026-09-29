#include "ctx.h"

typedef struct Entity {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Entity;

typedef struct SubEntry {
    s8 pad[0x16];
    s16 unk16;
} SubEntry;

typedef struct Ctx {
    s8 pad100[0x100];
    s32 unk100;
    s8 pad104[0x54];
    u16 unk158;
    s8 pad15A[0xCE];
    SubEntry *unk228;
} Ctx;

extern u8 D_800EC410[];
extern void func_8008FD10(s32, Entity *);
extern void EventCam_Start_8004D3BC(s32);

s32 func_8013EE2C(Entity *arg0) {
    s16 t;

    t = arg0->state;
    if (t != 1) {
        if (t < 2) {
            if (t == 0) {
                Ctx *ctxA;
                u32 baseA;
                SubEntry *e;

                baseA = (u32)D_800EC410;
                ctxA = (Ctx *)(baseA + 0x8000);
                e = (SubEntry *)((u8 *)ctxA->unk228 + arg0->unk8 * sizeof(SubEntry));
                if (e->unk16 > arg0->unkA) {
                    if (ctxA->unk158 == 8) {
                        arg0->state = 1;
                    }
                }
            }
        }
    } else {
        Ctx *ctxB;
        u32 baseB;

        baseB = (u32)D_800EC410;
        ctxB = (Ctx *)(baseB + 0x8000);
        if (ctxB->unk158 == 0) {
            func_8008FD10(arg0->unkE, arg0);
            func_8008FD10(arg0->unk10, arg0);
            if (arg0->unkC > 0) {
                EventCam_Start_8004D3BC(arg0->unkC - 1);
                ctxB->unk100 = 7;
            }
            arg0->state = 2;
        }
    }
    return 0;
}
