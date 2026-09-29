#include "ctx.h"

typedef struct Sub88 {
    char pad0[0x14];
    u16 unk14;
} Sub88;

typedef struct Entity {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x8];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    char pad80[0x8];
    Sub88 *unk88;
} Entity;

extern s32 D_80145D24;
extern void func_800573C0(Entity *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_801401D4(Entity *);

s32 func_80140244(Entity *arg0) {
    if (D_80145D24 != 0 || (arg0->unk50 >> 0x1C) != 0xB) {
        return 0;
    }
    func_800573C0(arg0, 0, 0, 0);
    Sound_PlaySE_800878D0(0x60);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(arg0, 0xB4);
    arg0->unk7F = 5;
    arg0->unk5C = arg0->unk88->unk14;
    func_801401D4(arg0);
    return 1;
}
