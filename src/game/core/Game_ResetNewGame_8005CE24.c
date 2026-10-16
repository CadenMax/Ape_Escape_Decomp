#include "ctx.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x26];
    u16 room;                           // Game.room
    u8 pad130[4];
    s16 transitionReq, clearStatus;        // Game.clearStatus
    u8 pad138[8];
    u8 vibration, remoteVib;            // Game.remoteVib
    u16 stereo, lives;                  // Game.lives
    u8 pad146[2];
    s32 stageClock;                     // Game.stageClock
    u8 pad14C[16];
    s16 slingFlashMax, slingGuidedMax, gameOvers; // Game.gameOvers
    u8 pad162[4];
    s16 arcadeGame;                     // Game.arcadeGame
    u8 pad168[2];
    s16 monkeyBookLevelIdx;             // Game.monkeyBookLevelIdx
    u8 pad16C[2];
    s16 monkeysCaught, energyChips, coins; // Game.coins
    u8 pad174[0x160];
    u8 selEra, selLevel;                // Game.selLevel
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

    ctx->vibration = 0;
    ctx->remoteVib = 0;
    ctx->transitionReq = 0;
    ctx->clearStatus = 0;
    ctx->stereo = 1;
    ctx->lives = 5;
    ctx->slingFlashMax = 9;
    ctx->slingGuidedMax = 9;
    ctx->monkeysCaught = 0;
    ctx->energyChips = 0;
    ctx->coins = 0;
    ctx->gameOvers = 0;
    D_800EC410_game.flags = 0;
    ctx->room = 0xFFFF;
    ctx->arcadeGame = 0;
    ctx->monkeyBookLevelIdx = 0;
    ctx->stageClock = 0;
    ctx->selEra = 0;
    ctx->selLevel = 0;
    ctx->unk104 = 2;
    ctx->vibration = 1;
    Sound_ResetVolume_80086500(1);
    Sound_SetStereo_80087D3C(ctx->stereo);
    Gadget_SetupOnRoomEnter_8007B1CC();
    Save_NewGame_80095A40();
    return 0;
}
