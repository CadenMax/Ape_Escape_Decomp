#include "ctx.h"

typedef struct AnimFrame {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} AnimFrame;

typedef struct Actor {
    /* 0x000 */ s8 pad0[0x44];
    /* 0x044 */ s16 unk44;
    /* 0x046 */ s16 unk46;
    /* 0x048 */ s8 pad48[2];
    /* 0x04A */ s16 unk4A;
    /* 0x04C */ s8 pad4C[0x5C - 0x4C];
    /* 0x05C */ u16 unk5C;
    /* 0x05E */ s16 unk5E;
    /* 0x060 */ s8 pad60[0x7F - 0x60];
    /* 0x07F */ u8 unk7F;
    /* 0x080 */ u8 unk80;
    /* 0x081 */ s8 pad81[0x88 - 0x81];
    /* 0x088 */ AnimFrame *unk88;
    /* 0x08C */ u16 unk8C;
    /* 0x08E */ s8 pad8E[0xA0 - 0x8E];
    /* 0x0A0 */ s16 unkA0;
    /* 0x0A2 */ s8 padA2[0xCB - 0xA2];
    /* 0x0CB */ s8 unkCB;
    /* 0x0CC */ s8 padCC[0xE0 - 0xCC];
    /* 0x0E0 */ u32 unkE0;
} Actor;

extern void func_80056BE4(s32, s32, s32);
extern void func_8005868C(Actor *, s32);
extern void func_80058154(Actor *, s32);
extern void func_8013D000(Actor *);

void func_8013D04C(Actor *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unk44 = 0x118;
        obj->unk4A = -0x4000;
        obj->unkA0 = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk46 = -0x12C;
        obj->unkE0 = (obj->unkE0 & 0xFCFFFFFF) | 0x01000000;
        func_80056BE4(0x3B, 0, obj->unkCB);
        obj->unk7F = 0;
        obj->unk5C = obj->unk88->unk0;
        if (obj->unk8C != 0) {
            func_8005868C(obj, 1);
        }
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->unk80) {
    case 1:
        func_8013D000(obj);
        break;
    case 2:
        obj->unk5E = 1;
        if (obj->unk88[obj->unk7F].unk0 + 0x14 < obj->unk5C) {
            func_8013D000(obj);
        }
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88->unk0;
        }
        break;
    }
}
