#include "ctx.h"
#include "player.h"

typedef struct {
    s16 vx;                             // 0x00 slope normal x
    s16 unk2;
    s16 vz;                             // 0x04 slope normal z
} Struct80066900;

extern Player D_800EC2A0_player;
extern u8 D_800EC38E_playerVelSettled;

extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetState_80064268(s32 arg0);

// Starts a slide. Player_Update calls it on surfaces 6/7 with no slope test (unless stateFlags class is 0xA0), and on other surfaces when just landed (flags & 0x4000000) or surface == -1, class not 0xA0/0xC0, and |slopeX| or |slopeZ| > D_800AF040_surfaceGrip[surface].slideSlope: with cookies left, SE 0x2B, upward velY clamped to 0, state 0x2F (slope along the facing, speed / 4) or 0x42 (against it, / 2).
void Player_StartSlide_80066900(Struct80066900 *normal) {
    s32 temp;

    if (D_800EC2A0_player.cookies > 0) {
        temp = (D_800EC2A0_player.dir.vx * normal->vx) + (D_800EC2A0_player.dir.vz * normal->vz);

        if (D_800EC2A0_player.velY < 0) {
            D_800EC2A0_player.velY = 0;
        }

        Sound_PlaySE_800878D0(0x2B);

        if (temp > 0) {
            Player_SetState_80064268(0x2F);
            D_800EC2A0_player.velX = D_800EC2A0_player.velX / 4;
            D_800EC2A0_player.velZ = D_800EC2A0_player.velZ / 4;
        } else {
            Player_SetState_80064268(0x42);
            D_800EC2A0_player.velX = D_800EC2A0_player.velX / 2;
            D_800EC2A0_player.velZ = D_800EC2A0_player.velZ / 2;
        }

        D_800EC38E_playerVelSettled = 0;
    }
}
