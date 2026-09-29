#include "ctx.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    AnimRange *unk88;
    u8 pad8C[0xE0 - 0x8C];
    s32 unkE0;
} Entity;

extern s32 func_8013D224(void);
extern s32 func_8013D1C4(Entity *);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013D294(Entity *e) {
    if (e->unkE0 & 1) {
        if (func_8013D224() != 0) {
            if (e->unk7F != 1) {
                e->unk7F = 1;
                e->unk5C = e->unk88[1].start;
            }
            e->unkE0 = e->unkE0 & ~1;
        }
    } else if (func_8013D1C4(e) != 0) {
        if (e->unk7F != 1) {
            e->unk7F = 1;
            e->unk5C = e->unk88[1].start;
        }
        e->unkE0 = e->unkE0 | 1;
    }

    if (e->unk7F == 1) {
        if (e->unk5C == e->unk88[e->unk7F].start + 0xF) {
            Obj_PlaySE_80055424(e, 0xAD);
        } else if (e->unk5C == e->unk88[e->unk7F].end) {
            e->unk7F = 0;
            e->unk5C = e->unk88[0].start;
        }
    }
}
