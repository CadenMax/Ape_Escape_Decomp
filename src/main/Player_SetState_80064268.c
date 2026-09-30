#include "ctx.h"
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
} Scratch64268;

extern Player D_800EC2A0_player;
extern u16 D_800EC2FE_playerState;
extern s16 D_800EC32C_playerBlendTimer;
extern s8 D_800EC392_heldGadget;
extern AnimSet D_800F4EA0_playerAnimSets[];
extern AnimEntry *D_800F4EA4_playerStateTable;

extern s32 Anim_FramePtr_80015260(Player *, u16);

// Switches Spike to state `newState` and starts blending into its animation.
// States below 0x80 come from the common table D_800F4EA4_playerStateTable, 0x80 and above from
// the held gadget's own table (D_800F4EA0_playerAnimSets[gadget + 1]); both are loaded from
// the player data at 0x80103000 by Player_Init_8003274C.
void Player_SetState_80064268(s32 newState) {
    Scratch64268 *sp = (Scratch64268 *)0x1F800000;
    AnimEntry *p;
    s32 state;
    u32 temp;

    D_800EC2A0_player.animSpeed = 0x1000;
    D_800EC2A0_player.animFrac = 0;
    if (D_800EC2A0_player.state < 0x80) {
        p = D_800F4EA4_playerStateTable;
    } else {
        p = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4;
    }
    sp->unk48 = p;

    if ((newState == 0 && D_800EC2A0_player.state != 0 &&
         D_800EC2A0_player.animFrame != p[D_800EC2A0_player.state & 0x7F].unk2 + 1) ||
        (newState == 0x24 && (state = D_800EC2FE_playerState) != newState && state != 0xE && state != 0x8D) ||
        (D_800EC2FE_playerState == 0x46 && newState == 0x47) ||
        (D_800EC2FE_playerState == 0x47 && newState == 0x46)) {
        D_800EC2A0_player.blendTimer = 5;
        D_800EC2A0_player.blendPose = Anim_FramePtr_80015260(&D_800EC2A0_player, D_800EC2A0_player.animFrame);
    } else if (newState != 0x24 || D_800EC2FE_playerState != newState) {
        D_800EC32C_playerBlendTimer = 0;
    }

    if (newState < 0x80) {
        sp->unk48 = D_800F4EA4_playerStateTable;
    } else {
        sp->unk48 = D_800F4EA0_playerAnimSets[D_800EC392_heldGadget + 1].unk4;
    }

    D_800EC2A0_player.state = newState;
    D_800EC2A0_player.animFrame = sp->unk48[newState % 0x80].unk0;

    if (newState < 0x80) {
        D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets[0].unk0;
    } else {
        D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk0;
    }

    temp = sp->unk48[D_800EC2A0_player.state & 0x7F].unk4;
    D_800EC2A0_player.stateFlags = ((temp >> 24) & 0xF) | ((temp >> 28) << 4);
}
