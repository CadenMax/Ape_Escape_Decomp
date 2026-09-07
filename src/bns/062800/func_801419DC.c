#include "ctx.h"

typedef struct Unk800E7860 {
    u8 unk0;
    u8 unk1;
} Unk800E7860;

typedef struct Unk80145D40 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char pad6[10];
} Unk80145D40;

typedef struct Entity {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
    char pad2E[0x8F - 0x2E];
    u8 unk8F;
    char pad90[0x240 - 0x90];
} Entity;

extern Unk800E7860 D_800E7860;
extern Unk80145D40 D_80145D40[];

void func_801419DC(Entity *arg0) {
    Unk80145D40 *p;

    arg0->unk8F = D_800E7860.unk1;
    D_800E7860.unk1++;
    p = &D_80145D40[arg0->unk8F];
    p->unk0 = arg0->unk24;
    p->unk2 = arg0->unk28 + 0x12C;
    p->unk4 = arg0->unk2C;
}
