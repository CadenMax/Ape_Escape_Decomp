#include "ctx.h"

typedef struct Blk8 {
    u8 b[8];
} Blk8;

typedef struct UnkB4E00 {
    u8 unk0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    Blk8 unkA;
    Blk8 unk12;
    u8 unk1A[0x12];
    s32 unk2C;
    u8 unk30[8];
    s32 unk38;
    u8 unk3C[0x30];
    s16 unk6C;
    u8 unk6E[0x42];
} UnkB4E00;

typedef struct StructC410 {
    u8 pad[0x8260];
    Blk8 unk8260;
    Blk8 unk8268;
} StructC410;

extern StructC410 D_800EC410;
extern void func_800493F4(void);
extern void func_8004C304(void);

void func_80047124(UnkB4E00 *arg0, s32 arg1) {
    arg0->unk6 = -0x172;
    arg0->unk8 = -0x6E;
    arg0->unk4 = 0x460;
    arg0->unkA = D_800EC410.unk8260;
    arg0->unk12 = D_800EC410.unk8268;
    arg0->unk38 = 0x460;
    arg0->unk2C = 0;
    arg0->unk6C = 0;
    switch (arg1) {
    case 1:
    case 3:
        func_800493F4();
        break;
    case 4:
    case 5:
        func_8004C304();
        break;
    }
}
