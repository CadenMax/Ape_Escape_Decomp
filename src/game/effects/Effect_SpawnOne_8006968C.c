#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 fade;                            // EffectPos.fade
    u8 unk7;
} Unk8006968CSub;

typedef struct {
    s8 type;                            // EffectParticle.type
    s8 mode;                            // EffectParticle.mode
    s8 unk2;
    s8 sp;                              // EffectParticle.sp
    s32 pc;                             // EffectParticle.pc
    u8 unk8[0xA];
    s8 w;                               // EffectParticle.w
    s8 h;                               // EffectParticle.h
    Unk8006968CSub pos;                 // EffectParticle.pos
    u8 unk1C[6];
    s16 wait;                           // EffectParticle.wait
    u8 unk24[6];
    s16 tpage;                          // EffectParticle.tpage
    u8 unk2C[4];
    s32 color;                          // EffectParticle.color
} Unk8006968C;

extern Unk8006968C *Effect_Alloc_800695A8(void);

// Starts one particle script `id` (scripts[id], or scripts[id - 200] for id >= 200) at the given position in the slot Effect_Alloc_800695A8 returns (a free one, else the next one with noEvict clear, else slot 0).
void Effect_SpawnOne_8006968C(s32 id, Unk8006968CSub *pos, s32 *scripts) {
    Unk8006968C *p;

    p = Effect_Alloc_800695A8();
    p->type = id;
    p->pos = *pos;

    if (id < 200) {
        p->pc = scripts[id];
    } else {
        p->pc = scripts[id - 200];
    }

    p->sp = -1;
    p->color = 0x2C000000;
    p->mode = 0;
    p->wait = 0;
    p->w = 0;
    p->h = 0;
    p->pos.fade = 0;
    p->unk2 = 0;
    p->tpage = 0x7C;
}
