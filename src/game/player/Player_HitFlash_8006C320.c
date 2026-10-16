#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern u8 D_800B4E48_playerBodyPoint[];

// Effect 0x10C at Spike's body point D_800B4E48_playerBodyPoint (posY - 0x80). Called only by Player_HandleContact, on a kind-11 hit (shape unk24 high byte not 0x6/0xA/0xB) whose shape flags & 0x3FFF are not 0x100.
// Was Player_HitBurst. In game (in-game check, 2026-10-08-ingame-tests-round1/q2-verdicts.tsv) a bright white-yellow ball of light on Spike's back
// that fades out over a few screenshots when he is hit; stubbed, it is gone.
void Player_HitFlash_8006C320(void) {
    Effect_Spawn_80069918(0x10C, D_800B4E48_playerBodyPoint);
}
