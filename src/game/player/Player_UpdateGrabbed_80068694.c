#include "ctx.h"
#include "pad.h"
#include "player.h"

typedef struct {
    u8 pad0[0x48];
    s32 states;                         // 0x48 current state table (PlayerAnimSet.states of set 0 below state 0x80, else of the held gadget's set)
    s32 transitions;                    // 0x4C held gadget's transition list (PlayerAnimSet.transitions)
    s32 script;                         // 0x50 held gadget's state script (PlayerAnimSet.script)
} Scratch;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    u8 pad20[4];
    u16 unk24;
} Spawn;

extern Player D_800EC2A0_player;
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];
extern Pad D_800E53E0_pad;

extern Spawn *Collision_GetShape_800721D0(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void Player_SetMode_8007B3D4(s32);
extern void Player_SetState_80064268(s32);

void Player_UpdateGrabbed_80068694(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Spawn *sp;
    u16 v;
    s32 t;

    if (D_800EC2A0_player.state < 0x80)
        t = (s32)D_800F4EA0_playerAnimSets[0].states;
    else
        t = (s32)D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].states;
    sc->states = t;
    sc->transitions = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].transitions;
    sc->script = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].script;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.animFrame += (D_800E53E0_pad.rightTravel + D_800E53E0_pad.leftTravel > 100) ? 2 : 1;

    if ((D_800EC2A0_player.contact >> 28) == 0xB) {
        sp = Collision_GetShape_800721D0(*(u16 *)&D_800EC2A0_player.contact & 0xFFF);
        if ((sp->unk24 & 0xFF00) == 0xB00) {
            D_800EC2A0_player.posX = sp->x;
            D_800EC2A0_player.posY = sp->y;
            D_800EC2A0_player.posZ = sp->z;
            D_800EC2A0_player.dir = sp->rot;
            Player_CheckTransitions_80064A38(D_800F4EA0_playerAnimSets[0].transitions);
            Player_CheckTransitions_80064A38(sc->transitions);
            return;
        }
    }

    Player_SetMode_8007B3D4(0);
    Player_SetState_80064268(0);
}
