#include "ctx.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x26];
    u16 unk12E;
    u8 pad130[4];
    s16 unk134, unk136;
    u8 pad138[8];
    u8 unk140, unk141;
    u16 unk142, unk144;
    u8 pad146[2];
    s32 unk148;
    u8 pad14C[16];
    s16 unk15C, unk15E, unk160;
    u8 pad162[4];
    s16 unk166;
    u8 pad168[2];
    s16 unk16A;
    u8 pad16C[2];
    s16 unk16E, unk170, unk172;
    u8 pad174[0x160];
    u8 unk2D4, unk2D5;
} Extra;

extern struct {
    u32 flags;
    u8 pad4[0x7FFC];
    Extra extra;
} D_800EC410_game;

extern s32 Sound_ResetVolume_80086500(s32);
extern s32 Sound_SetStereo_80087D3C(s32);
extern void Gadget_SetupOnRoomEnter_8007B1CC(void);
extern void Save_NewGame_80095A40(void);

s32 Game_ResetNewGame_8005CE24(void) {
    u32 base = (u32)&D_800EC410_game;
    Extra *ctx = (Extra *)(base + 0x8000);

    ctx->unk140 = 0;
    ctx->unk141 = 0;
    ctx->unk134 = 0;
    ctx->unk136 = 0;
    ctx->unk142 = 1;
    ctx->unk144 = 5;
    ctx->unk15C = 9;
    ctx->unk15E = 9;
    ctx->unk16E = 0;
    ctx->unk170 = 0;
    ctx->unk172 = 0;
    ctx->unk160 = 0;
    D_800EC410_game.flags = 0;
    ctx->unk12E = 0xFFFF;
    ctx->unk166 = 0;
    ctx->unk16A = 0;
    ctx->unk148 = 0;
    ctx->unk2D4 = 0;
    ctx->unk2D5 = 0;
    ctx->unk104 = 2;
    ctx->unk140 = 1;
    Sound_ResetVolume_80086500(1);
    Sound_SetStereo_80087D3C(ctx->unk142);
    Gadget_SetupOnRoomEnter_8007B1CC();
    Save_NewGame_80095A40();
    return 0;
}
