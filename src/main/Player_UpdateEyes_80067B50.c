#include "ctx.h"
#include "game.h"

typedef struct UnkB4E30 {
    u8 pad0[0x86];
    s16 unk86;
} UnkB4E30;

extern s16 D_800EC388;
extern Game D_800EC410;
extern UnkB4E30 *D_800B4E30;

extern s32 Cutscene_IsActive_8009B880(void);
extern void Player_SetEyeTexture_80067C68(s32);

// // Chooses Spike's eye strip for func_80067C68: 0 (open) in cutscenes, 1 with no cookies, 2 in idle animation 7, else a blink on a 120-frame cycle (1, 2, 1 at frames 0x72/0x74/0x76, 0 at 0). Called by Game_InGame.
void Player_UpdateEyes_80067B50(void) {
    s32 var_s0;
    u32 temp;

    var_s0 = -1;
    if (Cutscene_IsActive_8009B880() == 1) {
        var_s0 = 0;
    } else if (D_800EC388 <= 0) {
        var_s0 = 1;
    } else if ((D_800EC410.playerMode == 0xA) && (D_800B4E30->unk86 == 7)) {
        var_s0 = 2;
    }

    if (var_s0 < 0) {
        temp = D_800EC410.frame;
        switch (temp - ((temp / 120) * 120)) {
        case 0:
            var_s0 = 0;
            break;
        case 0x76:
            var_s0 = 1;
            break;
        case 0x72:
            var_s0 = 1;
            break;
        case 0x74:
            var_s0 = 2;
            break;
        }
    }

    if (var_s0 >= 0) {
        Player_SetEyeTexture_80067C68(var_s0);
    }
}
