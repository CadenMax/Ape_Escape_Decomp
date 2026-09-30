#include "ctx.h"
#include "pad.h"
#include "player.h"

typedef struct Range {
    u16 lo;
    u16 hi;
    s32 pad;
} Range;

typedef struct Scratch {
    u8 pad0[0x48];
    Range *unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[0x80 - 0x5C];
    s32 unk80;
} Scratch;

typedef struct Anim {
    s32 unk0;
    Range *unk4;
    s32 unk8;
    s32 unkC;
} Anim;

extern Player D_800EC2A0_player;
extern Anim D_800F4EA0_playerAnimSets[];
extern Range *D_800F4EA4_playerStateTable;
extern s32 D_800F4EA8_playerTransitions;
extern s8 D_800E5483_padStickLeftY;
extern Pad D_800E53E0_pad;
extern MATRIX D_800AE880_rotY10Neg;
extern MATRIX D_800AE860_rotY10Pos;

extern void Player_SetMode_8007B3D4(s32);
extern void Player_SetState_80064268(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);

void Player_UpdateClimb_80067D0C(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Player *p;
    s32 t;
    s32 dy;
    s32 v;
    Range *r;

    if (D_800EC2A0_player.state < 0x80) {
        r = D_800F4EA4_playerStateTable;
    } else {
        r = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4;
    }
    sc->unk48 = r;
    sc->unk4C = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk8;
    sc->unk50 = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unkC;
    t = D_800EC2A0_player.climbX - D_800EC2A0_player.targetDir.vx / 128;
    if (D_800EC2A0_player.posX != t) {
        D_800EC2A0_player.posX = (D_800EC2A0_player.posX + t) / 2;
    }
    t = D_800EC2A0_player.climbZ - D_800EC2A0_player.targetDir.vz / 128;
    if (D_800EC2A0_player.posZ != t) {
        D_800EC2A0_player.posZ = (D_800EC2A0_player.posZ + t) / 2;
    }
    D_800EC2A0_player.animFrame++;
    if (sc->unk80 == 0) {
        dy = -D_800E5483_padStickLeftY / 8;
    } else {
        dy = 0;
    }
    if (dy > 0) {
        dy *= 2;
    }
    D_800EC2A0_player.posY += dy;
    switch (D_800EC2A0_player.state) {
    case 0x38:
        break;
    case 0x3B:
    case 0x3C:
        p = &D_800EC2A0_player;
        if (p->climbY < p->posY) {
            Player_SetMode_8007B3D4(0);
            p->posX -= p->dir.vx / 32;
            p->posZ -= p->dir.vz / 32;
            p->velX = -p->dir.vx * 16;
            p->velZ = -p->dir.vz * 16;
            Player_SetState_80064268(0);
        } else if (dy <= 0) {
            Player_SetState_80064268(0x39);
        }
        break;
    case 0x39:
        if (dy > 0) {
            Player_SetState_80064268(0x3B);
        } else if (dy < 0) {
            Player_SetState_80064268(0x3A);
        }
        break;
    case 0x3A:
        if (dy > 0) {
            Player_SetState_80064268(0x3B);
            break;
        }
        p = &D_800EC2A0_player;
        if (p->posY < p->climbY - p->climbHeight) {
            if (p->climbToLedge == 1) {
                Player_SetMode_8007B3D4(0);
                p->velX = 0;
                p->velY = 0;
                p->velZ = 0;
                p->posY = p->climbY - p->climbHeight - 0x100;
                Player_SetState_80064268(0xE);
                return;
            }
            p->posY = p->climbY - p->climbHeight;
        }
        if (dy == 0) {
            v = D_800EC2A0_player.animFrame - sc->unk48[D_800EC2A0_player.state].lo;
            if (v == 5 || v == 0xF) {
                Player_SetState_80064268(0x39);
            }
        }
        break;
    default:
        Player_SetState_80064268(0x38);
        break;
    }
    Player_CheckTransitions_80064A38(D_800F4EA8_playerTransitions);
    Player_CheckTransitions_80064A38(sc->unk4C);
    if (sc->unk80 == 0) {
        if (D_800E53E0_pad.stick.b[2] >= 0x79) {
            func_800300D0(&D_800AE880_rotY10Neg, &D_800EC2A0_player.targetDir, &D_800EC2A0_player.targetDir);
        }
        if (D_800E53E0_pad.stick.b[2] < -0x78) {
            func_800300D0(&D_800AE860_rotY10Pos, &D_800EC2A0_player.targetDir, &D_800EC2A0_player.targetDir);
        }
    }
    Vec_TurnTowardXZ_80066CF0(&D_800EC2A0_player.targetDir, &D_800EC2A0_player.dir, 0x155);
    p = &D_800EC2A0_player;
    if (p->animFrame < sc->unk48[p->state].lo) {
        p->animFrame = sc->unk48[p->state].hi;
    }
    if (p->animFrame > sc->unk48[p->state].hi) {
        p->animFrame = sc->unk48[p->state].lo;
    }
    if (p->posY < p->climbY - p->climbHeight) {
        p->posY = p->climbY - p->climbHeight;
    }
    if (p->climbY < p->posY) {
        p->posY = p->climbY;
    }
    if ((sc->unk54 & sc->unk58 & 0xA) && D_800EC2A0_player.state != 0x38) {
        Player_SetState_80064268(8);
        D_800EC2A0_player.posX -= D_800EC2A0_player.dir.vx / 32;
        D_800EC2A0_player.posZ -= D_800EC2A0_player.dir.vz / 32;
        D_800EC2A0_player.velX = -D_800EC2A0_player.dir.vx * 16;
        D_800EC2A0_player.velZ = -D_800EC2A0_player.dir.vz * 16;
        D_800EC2A0_player.velY = 0xFFFE2000;
        Player_SetMode_8007B3D4(0);
        return;
    }
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.velX = 0;
}
