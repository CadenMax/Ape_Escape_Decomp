#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[0x8];
    AnimEntry *unk88;
    u8 pad8C[0xE];
    s16 unk9A;
    u8 pad9C[0x2];
    s16 unk9E;
    u8 padA0[0x6];
    s16 unkA6;
} Entity;

typedef struct Camera {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x4];
    s32 unk2C;
} Camera;

extern Camera D_800EC2A0_player;
extern u16 D_800AE9D0;

extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_800555F8(Entity *, s32);
extern void func_80056364(Entity *, s32);
extern s16 func_80056030(Entity *, s32, s32, s32);
extern void func_80055738(Entity *, s32, s32, s32, s32);

void func_8013D790(Entity *this) {
    s32 dx;
    s32 dy;
    s32 dist;
    u16 frame;
    AnimEntry *entry;
    s16 ret;
    u32 tmp;

    dx = this->unk9A - D_800EC2A0_player.unk24;
    dy = this->unk9E - D_800EC2A0_player.unk2C;
    dist = (dx * dx) + (dy * dy);
    if (dist < (s32) (this->unkA6 * this->unkA6)) {
        frame = this->unk5C + 3;
        entry = (AnimEntry *) (this->unk7F * sizeof(AnimEntry) + (u32) this->unk88);
        this->unk5C = frame;
        if (frame >= entry->unk2) {
            this->unk5C = entry->unk0;
            Obj_PlaySE_80055424(this, 0xBB);
        }
        func_800555F8(this, 0x13);
        func_80056364(this, 0x40);
        return;
    }
    if (dist >= 0x641) {
        ret = func_80056030(this, 0x28, 2, 0);
        func_80055738(this, this->unk9A, 0, this->unk9E, ret);
        func_80056364(this, 0x40);
        if (this->unk5C == (this->unk88 + this->unk7F)->unk2 - 1) {
            tmp = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = tmp;
            if (((tmp >> 8) & 0xF) == 0) {
                this->unk5C = (this->unk88 + this->unk7F)->unk0;
            }
        }
    }
}
