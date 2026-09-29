#include "ctx.h"

typedef struct AnimEntry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimEntry;

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ u8 pad48[0x14];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[0x1E];
    /* 0x7C */ s8 unk7C;
    /* 0x7D */ u8 pad7D[2];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 pad81[7];
    /* 0x88 */ AnimEntry *unk88;
    /* 0x8C */ u8 pad8C[0x14];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 padA2[0x20];
    /* 0xC2 */ s16 unkC2;
    /* 0xC4 */ u8 padC4[0xB];
    /* 0xCF */ u8 unkCF;
    /* 0xD0 */ u8 padD0[0x10];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern void func_80051E54(Entity *);
extern void func_80051DEC(Entity *);
extern void func_80052058(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80058154(Entity *, s32);
extern void func_80140E9C(Entity *);
extern void func_80140EDC(Entity *);
extern void func_80140F20(Entity *);

void func_80140F9C(Entity *p) {
    s32 state;

    if (!((p->unkE0 >> 3) & 1)) {
        p->unk44 = 0xFA;
        p->unk46 = 0x200;
        p->unk7C = -1;
        p->unk80 = 1;
        p->unkA0 = 0;
        p->unk7F = 0;
        p->unkE0 = p->unkE0 & ~0x1000;
        p->unk5C = p->unk88[0].unk0;
        func_80051E54(p);
        func_80052058(p, 0x84);
        p->unkC2 = 0;
        p->unkE0 = p->unkE0 | 8;
    }
    if (p->unkCF == 1) {
        p->unk80 = 2;
        p->unk7F = 1;
        p->unk5C = p->unk88[1].unk0;
        func_80051DEC(p);
        func_80052058(p, 0x84);
        Obj_PlaySE_80055424(p, 0x5C);
    }
    p->unkCF = 0;
    func_80058154(p, p->unk44);
    state = p->unk80;
    if (state == 2) {
        goto state2;
    }
    if (state <= 2) {
        goto end;
    }
    if (state == 3) {
        goto state3;
    }
    if (state == 4) {
        goto state4;
    }
    goto end;

state2:
    if (p->unk5C >= p->unk88[p->unk7F].unk2) {
        p->unk80 = 3;
        p->unk7F = state;
        p->unk5C = p->unk88[2].unk0;
        p->unkC2 = 0x12C;
        func_80140E9C(p);
        func_80140F20(p);
    }
    goto end;

state3:
    if (p->unkC2 != 0) {
        p->unkC2 = p->unkC2 - 1;
    } else {
        p->unk80 = 4;
        p->unk7F = state;
        p->unk5C = p->unk88[3].unk0;
        func_80140EDC(p);
        Obj_PlaySE_80055424(p, 0x5E);
    }
    goto end;

state4:
    if (p->unk5C >= p->unk88[p->unk7F].unk2) {
        p->unk80 = 1;
        p->unk7F = 0;
        p->unk5C = p->unk88[0].unk0;
        func_80052058(p, 0x19);
        func_80051E54(p);
    }
end:
    ;
}
