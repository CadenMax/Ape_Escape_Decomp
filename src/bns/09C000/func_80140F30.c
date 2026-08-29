#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Actor;

typedef struct {
    u8 unk0[0xE];
    s16 unkE;
    u8 unk10[0x8];
    u16 unk18;
    u8 unk1A[0x1E];
} Entity;

typedef struct {
    u8 unk0[0x16];
    s16 unk16;
    u8 unk18[0x8];
} SubEntry;

typedef struct {
    u8 unk0[0x8132];
    u16 unk8132;
    u8 unk8134[0xE0];
    Entity *unk8214;
} Globals;

extern Globals D_800EC410;
extern SubEntry *D_800B4E24;

extern void func_801402D8(Entity *e, s32 idx);
extern void func_801402F8(void);

s32 func_80140F30(Actor *arg0) {
    Entity *e;
    s16 idx;

    e = &D_800EC410.unk8214[arg0->unk4];
    if (D_800EC410.unk8132 == 0) {
        arg0->unk2 = 0;
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
    } else {
        arg0->unk2 = 5;
        idx = e->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        func_801402D8(e, idx);
        func_801402F8();
    }
    arg0->unk6 = 0;
    return 0;
}
