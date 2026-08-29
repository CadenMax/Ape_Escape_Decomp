#include "ctx.h"

typedef struct {
    char pad[0x20];
} Obj20;

typedef struct {
    Obj20 *unk00;
    s8 pad04[6];
    u8 unk0A;
    s8 pad0B[0x19];
    char unk24[8];
} Ent;

extern Obj20 *D_800B4E24;
extern u8 D_801443A4[];
extern char D_801443B0[][8];
extern Ent D_80145458[];

void func_801428A4(void) {
    s32 i;
    Ent *p;

    for (i = 0, p = D_80145458; i < 12; i++, p++) {
        p->unk0A = 0;
        p->unk00 = &D_800B4E24[D_801443A4[i]];
        memcpy(p->unk24, D_801443B0[i], 8);
    }
}
