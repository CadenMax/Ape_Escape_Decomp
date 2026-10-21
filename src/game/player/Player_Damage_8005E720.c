//  Investigation: Archipelago's USA SPIKE_INVINCIBILITY_ADDR (0x8005E748)
// maps to PAL 0x8005E778, inside this function, not to its entry. The retail
// instruction is sh v0,0xE8(v1); the randomiser changes its offset to 0xE0.
// This body subtracts n from the signed halfword at D_800EC2A0_player+0xE8,
// clamps negative results to zero, then makes a call and writes other state.
// Archipelago labels the low byte cookieAddress and the next byte
// instakillAddress. PAL runtime: a Ancient Plain enemy hit called this with 1
// from 0x80067450 (Player_HandleContact_80067028), changing this halfword from 5 to 4;
// the idle controls did not call it. The hit reproduced from a saved scene.
// This supports a damage role, but not the byte labels or an exclusive role.
// The function was named Player_Damage on 2026-09-29 and the halfword is now
// Player.cookies; other damage sources and lethal hits were not part of this trace.
// Pinned references, input-preparation caveat and runtime evidence:
// docs/function-identification.md#mainplayer_damage_8005e720
//
#include "ctx.h"
#include "hud.h"
#include "player.h"
#include "game.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern HudPanels D_800F4E70_hudPanels;

extern void Hud_ShowCookies_8005E45C(s32);

// Takes `n` cookies from Spike (the halfword D_800EC388_playerCookies). Traced on an enemy hit
// in PCSX-Redux (docs/function-identification.md), and PlayerAct_Land calls it
// with 1 for fall damage.
void Player_Damage_8005E720(s32 n) {
    s32 left;

    if ((n != 0) && (D_800EC410_game.stage != 0x20) && (D_800EC410_game.stage != 0x1F)) {
        left = D_800EC2A0_player.cookies - n;
        if (left >= 0) {
            D_800EC2A0_player.cookies = left;
        } else {
            D_800EC2A0_player.cookies = 0;
        }

        Hud_ShowCookies_8005E45C(1);
        D_800F4E70_hudPanels.lastDamage = n;
        D_800F4E70_hudPanels.unk16 = 0xC;
        D_800EC2A0_player.hurtTimer = 0x3C;
        D_800EC2A0_player.hurtLatch = 1;
    }
}
