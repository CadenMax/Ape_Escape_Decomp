#include "ctx.h"

typedef struct Tex16 {
    u8 pad0[0x10];
} Tex16;

typedef struct Part {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    Tex16 *unk24;
} Part;

extern Part D_80168970_particles[];
extern s16 D_8012CEC4_particleLife[];
extern s16 D_8012CED4_particleTex[];
extern Tex16 D_80135EA0_textures[];

void Boxing_ClearParticles_801101FC(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        D_80168970_particles[i].unk21 = 0;
    }
}

Part *func_80110244(s16 x, s16 y, s16 z, s16 type, u16 arg4) {
    Part *p;
    Tex16 *tex;
    u8 c;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; i++, p++) {
        if (p->unk21 == 0) {
            break;
        }
    }
    if (i >= 8) {
        return 0;
    }
    p->unk10 = x << 8;
    p->unk14 = y << 8;
    p->unk18 = z << 8;
    p->unk0 = x;
    p->unk2 = y;
    p->unk4 = z;
    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk20 = type;
    tex = &D_80135EA0_textures[D_8012CED4_particleTex[type]];
    p->unk23 = 0;
    p->unk24 = tex;
    c = D_8012CEC4_particleLife[type];
    p->unk22 = arg4;
    p->unk21 = c;
    return p;
}
