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
    u32 *animData;                      // animation data (after the anim table)
    u8 pad1C[0x40];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction x
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end; < 0 holds the last frame in GameOver_DrawCharacter_80136AA0 (the character)
    s16 unk72;
    u32 *anims;                         // {start, end} per animation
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
        D_80136F00_models[i].animData = q + *q + 1;
        D_80136F00_models[i].anims = (u32 *)hdr + hdr->t[i].off + 1;
        D_80136F00_models[i].animFrame = 0;
        D_80136F00_models[i].anim = 0;
        D_80136F00_models[i].loopAnim = 0;
        D_80136F00_models[i].unk72 = 0;
        D_80136F00_models[i].dirX = 0;
        D_80136F00_models[i].dirY = 0;
        D_80136F00_models[i].dirZ = -0x1000;
    }

    return 0;
}
