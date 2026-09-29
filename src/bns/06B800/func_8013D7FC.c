#include "ctx.h"

typedef struct Unk88 {
    u8 pad0[4];
    u16 unk4;
} Unk88;

typedef struct Actor {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7C - 0x5E];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Unk88 *unk88;
} Actor;

typedef struct Unk142CA0 {
    u8 pad0[0x2C];
    u32 unk2C;
} Unk142CA0;

extern Unk142CA0 D_80142CA0;
extern u32 D_80142CD8;

extern void func_80072078(Unk142CA0 *);
extern void func_8007CE24(u32 *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_800881F8(s32);

void func_8013D7FC(Actor *arg0) {
    if ((D_80142CA0.unk2C >> 0x1C) == 0xB) {
        func_80072078(&D_80142CA0);
        func_8007CE24(&D_80142CD8);
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
        Sound_PlaySE_800878D0(0xAC);
        Sound_PlaySE_800878D0(0xAD);
        func_800881F8(arg0->unk7C);
    }
}
