#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Actor {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 pad83[0x88 - 0x83];
    Anim *unk88;
    u8 pad8C[0x94 - 0x8C];
    s16 unk94;
    u8 pad96[0x98 - 0x96];
    s16 unk98;
    u8 pad9A[0xC8 - 0x9A];
    u8 unkC8;
} Actor;

extern s32 func_8013D280(void);
extern void func_8013E88C(Actor *);
extern s32 func_80055390(Actor *, s32);
extern void func_8013EC24(Actor *);
extern void func_80055A08(Actor *, s32);
extern void func_8013EBC0(Actor *);
extern void func_8013E4E0(Actor *);
extern void func_8013E864(void);

s32 func_8013EC70(Actor *arg0) {
    s32 temp_s1;

    if (func_8013D280() != 0) {
        func_8013E88C(arg0);
        return 1;
    }
    if (arg0->unk82 != 0) {
        temp_s1 = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
        if (func_80055390(arg0, 0) != 0) {
            arg0->unk94 = 0;
            arg0->unk98 = 0;
        }
        func_8013EC24(arg0);
        func_80055A08(arg0, 0x1C);
        func_8013EBC0(arg0);
        func_8013E4E0(arg0);
        if (arg0->unk81 == 0 && temp_s1 == 0x20) {
            func_8013E864();
            arg0->unkC8 = 0;
            return 1;
        }
        return 1;
    }
    return 0;
}
