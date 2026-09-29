#include "ctx.h"

typedef struct {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x0C];
    u8 unk24[0x3C];
    u8 unk60[0x10];
} Actor;

typedef struct {
    u8 pad[0x4078];
} Item;

typedef struct {
    u8 unk00[0x0C];
    s32 unk0C;
    u8 unk10[0x70];
    Item items[1];
} Manager;

extern Actor D_801417F8[];
extern Manager D_800EC410;
extern u8 D_800E7DC0[];

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void func_80016EDC(Item *, u8 *, Actor *);

void func_8013ECD8(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Actor *self;

    self = &D_801417F8[arg0];
    if (func_80051430(self->unk24, 0, 0) == 0) {
        sp10[0] = sp10[1] = sp10[2] = arg1 << 8;
        func_8001486C(self->unk60, self->unk14);
        func_80030E80(self->unk14, sp10);
        Model_PoseBones_800157A0(self, 3);
        Model_ProjectVerts_80016A80(self);
        func_80016EDC(&D_800EC410.items[D_800EC410.unk0C], D_800E7DC0, self);
    }
}
