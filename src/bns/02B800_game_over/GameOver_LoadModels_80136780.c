#include "ctx.h"
#include "game.h"

typedef struct {
    u16 off;
    u16 pad;
} Ent;

typedef struct {
    u32 unk0;
    Ent m[2];
    Ent t[2];
    Ent s[1];
} Hdr;

typedef struct {
    u8 pad0[0x18];
    u32 *unk18;
    u8 pad1C[0x40];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xA];
    s16 unk70;
    s16 unk72;
    u32 *unk74;
    u8 pad78[0x10];
} Model;

extern Game D_800EC410_game;
extern u32 *D_800B4E24_roomModels;
extern Model D_80136F00_models[2];
extern void *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(void *, u32 *);
extern void Model_Bind_80015AE0(Model *, u32 *);
s32 GameOver_LoadModels_80136780(void) {
    Hdr *hdr = (Hdr *)0x80154000;
    u32 *q;
    s32 i;

    D_800EC410_game.modelCount = 2;
    D_800B4E24_roomModels = Mem_Smalloc_8008C17C(0x40);
    for (i = 0; i < D_800EC410_game.modelCount; i++) {
        RoomModel_Bind_80015C54(D_800B4E24_roomModels + i * 8, (u32 *)hdr + hdr->s[i].off);
    }
    for (i = 0; i < 2; i++) {
        Model_Bind_80015AE0(&D_80136F00_models[i], (u32 *)hdr + hdr->m[i].off);
        q = (u32 *)(hdr->t[i].off * 4 + (s32)hdr);
        D_80136F00_models[i].unk18 = q + *q + 1;
        D_80136F00_models[i].unk74 = (u32 *)hdr + hdr->t[i].off + 1;
        D_80136F00_models[i].unk5C = 0;
        D_80136F00_models[i].unk5E = 0;
        D_80136F00_models[i].unk70 = 0;
        D_80136F00_models[i].unk72 = 0;
        D_80136F00_models[i].unk60 = 0;
        D_80136F00_models[i].unk62 = 0;
        D_80136F00_models[i].unk64 = -0x1000;
    }
    return 0;
}
