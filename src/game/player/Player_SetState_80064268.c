#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x48];
    PlayerAnimState *states;            // 0x48 current state table (PlayerAnimSet.states of set 0 below state 0x80, else of the held gadget's set)
} Scratch64268;

extern Player D_800EC2A0_player;
extern u16 D_800EC2FE_playerState;
extern s16 D_800EC32C_playerBlendTimer;
extern s8 D_800EC392_heldGadget;
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];
extern PlayerAnimState *D_800F4EA4_playerStateTable;

extern s32 Anim_FramePtr_80015260(Player *, u16);

// Switches Spike to state `newState`: animSpeed 0x1000, animFrac 0, animFrame = the state's start frame,
// animData and stateFlags from the tables. Only some changes (to 0 before the old animation ended, into
// 0x24 from most states, 0x46 <-> 0x47) start the 5-frame blend from the current pose; others clear blendTimer.
// States below 0x80 come from the common table D_800F4EA4_playerStateTable, 0x80 and above from
// the held gadget's own table (D_800F4EA0_playerAnimSets[gadget + 1]); sets 0-9 are loaded from
// the player data at 0x80103000 by Player_Init_8003274C, set 10 (gadget 9, idle animation mode 10) by Player_SetIdleAnim_80032AFC.
void Player_SetState_80064268(s32 newState) {
    Scratch64268 *sp = (Scratch64268 *)0x1F800000;
    PlayerAnimState *p;
    s32 state;
    u32 temp;

    D_800EC2A0_player.animSpeed = 0x1000;
    D_800EC2A0_player.animFrac = 0;

    if (D_800EC2A0_player.state < 0x80) {
        p = D_800F4EA4_playerStateTable;
    } else {
        p = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].states;
    }

    sp->states = p;

    if ((newState == 0 && D_800EC2A0_player.state != 0 &&
         D_800EC2A0_player.animFrame != p[D_800EC2A0_player.state & 0x7F].end + 1) ||
        (newState == 0x24 && (state = D_800EC2FE_playerState) != newState && state != 0xE && state != 0x8D) ||
        (D_800EC2FE_playerState == 0x46 && newState == 0x47) ||
        (D_800EC2FE_playerState == 0x47 && newState == 0x46)) {
        D_800EC2A0_player.blendTimer = 5;
        D_800EC2A0_player.blendPose = Anim_FramePtr_80015260(&D_800EC2A0_player, D_800EC2A0_player.animFrame);
    } else if (newState != 0x24 || D_800EC2FE_playerState != newState) {
        D_800EC32C_playerBlendTimer = 0;
    }

    if (newState < 0x80) {
        sp->states = D_800F4EA4_playerStateTable;
    } else {
        sp->states = D_800F4EA0_playerAnimSets[D_800EC392_heldGadget + 1].states;
    }

    D_800EC2A0_player.state = newState;
    D_800EC2A0_player.animFrame = sp->states[newState % 0x80].start;

    if (newState < 0x80) {
        D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets[0].frames;
    } else {
        D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].frames;
    }

    temp = sp->states[D_800EC2A0_player.state & 0x7F].flags;
    D_800EC2A0_player.stateFlags = ((temp >> 24) & 0xF) | ((temp >> 28) << 4);
}
