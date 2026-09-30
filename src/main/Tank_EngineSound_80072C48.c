#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct80072C48;

typedef struct {
    s16 unk0;
    s16 unk2;
} StructSfxHandle;

extern Game D_800EC410_game;
extern StructSfxHandle D_800B21B4_tankEngineSe;
extern s16 D_800B221C_tankRumble;
extern s16 D_800B221E_tankRumbleTimer;
extern u32 D_800E5480_padStick;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);

// // Tank engine (twin of RCCar_EngineSound): in player mode 1 (riding the tank), keeps looping SE 0xAD while it moves or buttons are held and rumbles every third frame; stops the loop otherwise. Collision_Update type 1.
s32 Tank_EngineSound_80072C48(Struct80072C48 *shape) {
    if (D_800EC410_game.playerMode == 1) {
        if (D_800B221E_tankRumbleTimer == 0) {
            D_800B221C_tankRumble = 0x6E;
            D_800B221E_tankRumbleTimer = 2;
        } else {
            D_800B221C_tankRumble = 0;
            D_800B221E_tankRumbleTimer = D_800B221E_tankRumbleTimer - 1;
        }
        if (shape->unkC != 0 || shape->unk14 != 0 || (D_800E5480_padStick & 0xFF00FF00) != 0) {
            goto play;
        }
    }
    if (D_800B21B4_tankEngineSe.unk2 != 0) {
        Sound_StopSE_80088144(0xAD, D_800B21B4_tankEngineSe.unk0);
        D_800B21B4_tankEngineSe.unk2 = 0;
    }
    D_800B221E_tankRumbleTimer = 0;
    D_800B221C_tankRumble = 0;
    return 0;
play:
    if (D_800B21B4_tankEngineSe.unk2 == 0) {
        D_800B21B4_tankEngineSe.unk0 = Sound_PlayLooped_800879B8(0, 0xAD);
        D_800B21B4_tankEngineSe.unk2 = 1;
    }
    if (D_800B221C_tankRumble > 0) {
        Pad_Vibrate_8001418C(1, D_800B221C_tankRumble, D_800B221E_tankRumbleTimer);
    }
    return 0;
}
