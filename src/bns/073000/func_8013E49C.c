#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    AnimEntry *unk88;
    u8 pad8C[0xE0 - 0x8C];
    s32 unkE0;
} Actor;

typedef struct Sprite {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 padC[0x78 - 0xC];
} Sprite;

extern Sprite D_801418F8;
extern u16 D_800EC410;

extern void func_8013E3B4(Actor *);
extern s32 func_8005830C(Actor *, s32);
extern void func_8013E310(Actor *, Sprite *, s32, s32);
extern void func_8006F2D4(void *, Sprite *, u16);

void func_8013E49C(Actor *arg0, void *arg1) {
    if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2) {
        D_801418F8.unk0 += D_801418F8.unk6;
        D_801418F8.unk0 += D_801418F8.unk8;
        D_801418F8.unk0 += D_801418F8.unkA;
    } else {
        func_8013E3B4(arg0);
    }
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 2;
        arg0->unkE0 |= 1;
    }
    func_8013E310(arg0, &D_801418F8, 0x78, 0x78);
    func_8006F2D4(arg1, &D_801418F8, D_800EC410);
}
