#include "ctx.h"
#include "pad.h"
#include "player.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimEntry;

typedef struct {
    s32 unk0;
    AnimEntry *unk4;
    s32 unk8;
    s32 unkC;
} AnimSet;

typedef struct {
    u8 pad0[0x48];
    AnimEntry *unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[0x64 - 0x5C];
    u16 unk64;
    u8 pad66[0x80 - 0x66];
    s32 unk80;
} Scratch;

extern Player D_800EC2A0_player;
extern u16 D_800EC2FE_playerState;
extern AnimSet D_800F4EA0_playerAnimSets[];
extern AnimEntry *D_800F4EA4_playerStateTable;
extern s32 D_800F4EA8_playerTransitions;
extern u8 D_800E69D6_camSlingshotAim;
extern Pad D_800E53E0_pad;
extern u16 D_800E5558_padLeftState;

extern void Camera_EndSlingshotAim_8004B530(void);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);
extern void Player_SetState_80064268(s32);
extern s32 Player_CheckTransitions_80064A38(s32);
extern void Player_SetMode_8007B3D4(s32);

void Player_UpdateSegment_80068244(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Player *c;
    Player *d;
    AnimEntry *p;
    s32 t;
    s32 u;
    s32 x;
    s32 s;

    if (D_800EC2A0_player.state < 0x80) {
        p = D_800F4EA4_playerStateTable;
    } else {
        p = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4;
    }
    c = &D_800EC2A0_player;
    sp->unk48 = p;
    sp->unk4C = D_800F4EA0_playerAnimSets[c->heldGadget + 1].unk8;
    sp->unk50 = D_800F4EA0_playerAnimSets[c->heldGadget + 1].unkC;
    c->velZ = 0;
    c->velX = 0;
    c->velY = 0;
    x = (c->segAX * (t = c->segPos) + c->segBX * (u = 0x1000 - t)) / 4096;
    if (c->posX != x) {
        c->posX = (c->posX + x) / 2;
    }
    x = (c->segAY * t + c->segBY * u) / 4096;
    if (c->posY != x) {
        c->posY = (c->posY + x) / 2;
    }
    x = (c->segAZ * t + c->segBZ * u) / 4096;
    if (c->posZ != x) {
        c->posZ = (c->posZ + x) / 2;
    }
    c->animFrame++;
    if (D_800E69D6_camSlingshotAim == 1) {
        Camera_EndSlingshotAim_8004B530();
    }
    if (sp->unk80 == 0 && D_800E53E0_pad.leftMag != 0) {
        Vec_TurnTowardXZ_80066CF0(&D_800E53E0_pad.leftWorld, &c->dir, 0x155);
    }
    s = 0;
    switch (D_800EC2FE_playerState) {
    case 0x3D:
        break;
    case 0x40:
    case 0x41:
        s = D_800EC2A0_player.dir.vx * D_800EC2A0_player.segDir.vx + D_800EC2A0_player.dir.vz * D_800EC2A0_player.segDir.vz;
        s = s / D_800EC2A0_player.segLen;
        s = (s * sp->unk64) >> 15;
        break;
    case 0x3F:
        if (sp->unk64 != 0) {
            Player_SetState_80064268(0x41);
        }
        break;
    case 0x3E:
        if (sp->unk64 != 0) {
            Player_SetState_80064268(0x40);
        }
        break;
    default:
        Player_SetState_80064268(0x3D);
        break;
    }
    D_800EC2A0_player.segPos -= s;
    D_800EC2A0_player.segPos = (D_800EC2A0_player.segPos < 0) ? 0 : ((D_800EC2A0_player.segPos > 0x1000) ? 0x1000 : D_800EC2A0_player.segPos);
    Player_CheckTransitions_80064A38(D_800F4EA8_playerTransitions);
    Player_CheckTransitions_80064A38(sp->unk4C);
    if ((sp->unk54 & sp->unk58 & 0xA) && (d = &D_800EC2A0_player)->state != 0x3D) {
        Player_SetState_80064268(0x35);
        if (D_800E5558_padLeftState == 0) {
            d->velX = 0;
            d->velZ = 0;
        } else {
            d->velX = d->dir.vx << 4;
            d->velZ = d->dir.vz << 4;
        }
        D_800EC2A0_player.velY = 0xFFFC0000;
        D_800EC2A0_player.prevVelY = 0xFFFC0000;
        *(s32 *)&D_800EC2A0_player.targetDir = *(s32 *)&D_800EC2A0_player.dir;
        *(s32 *)&D_800EC2A0_player.targetDir.vz = *(s32 *)&D_800EC2A0_player.dir.vz;
        Player_SetMode_8007B3D4(0);
    } else {
        d = &D_800EC2A0_player;
        if (!(d->flags & 4)) {
            Player_SetMode_8007B3D4(0);
            Player_SetState_80064268(0x24);
        }
        ((MATRIX *)d->boneMats)->t[1] = -0x100;
        ((MATRIX *)d->boneMats)->t[0] = 0;
        ((MATRIX *)d->boneMats)->t[2] = 0;
    }
}
