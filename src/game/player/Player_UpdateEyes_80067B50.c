#include "ctx.h"
#include "game.h"

typedef struct UnkB4E30 {
    u8 pad0[0x86];
    s16 variant;                        // 0x86 idle animation variant 0-7 (also Game.lastIdleAnim)
} UnkB4E30;

extern s16 D_800EC388_playerCookies;
extern Game D_800EC410_game;
extern UnkB4E30 *D_800B4E30_idleAnim;

extern s32 Cutscene_IsActive_8009B880(void);
extern void Player_SetEyeTexture_80067C68(s32);

// Chooses Spike's eye strip for Player_SetEyeTexture_80067C68: 0 (open) in cutscenes, 1 with no cookies, 2 in idle animation 7, else a blink on a 120-frame cycle (1, 2, 1 at frames 0x72/0x74/0x76, 0 at 0). Called by Game_InGame on every non-exit frame (transitionReq != 6).
void Player_UpdateEyes_80067B50(void) {
    s32 eye;
    u32 temp;

    eye = -1;

    if (Cutscene_IsActive_8009B880() == 1) {
        eye = 0;
    } else if (D_800EC388_playerCookies <= 0) {
        eye = 1;
    } else if ((D_800EC410_game.playerMode == 0xA) && (D_800B4E30_idleAnim->variant == 7)) {
        eye = 2;
    }

    if (eye < 0) {
        temp = D_800EC410_game.frame;
        switch (temp - ((temp / 120) * 120)) {
        case 0:
            eye = 0;
            break;
        case 0x76:
            eye = 1;
            break;
        case 0x72:
            eye = 1;
            break;
        case 0x74:
            eye = 2;
            break;
        }
    }

    if (eye >= 0) {
        Player_SetEyeTexture_80067C68(eye);
    }
}
