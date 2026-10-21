#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void MessageObj_Activate_80071814(s32 arg0, s32 arg1);
extern void Effect_SpawnXYZ_80069944(s32 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 MessageObj_Update_80091258(Mechanism *e) {
    RoomObj *ent;
    s32 dist;
    u8 mode;

    mode = D_800EC410_game.transitionReq.b;
    if (mode == 0x17 || mode == 7 || mode == 0x15) {
        return 0;
    }

    ent = &D_800EC410_game.roomObjs[e->roomObj];
    dist = Vec_Length_80046638(D_800EC2A0_player.posX - ent->x, D_800EC2A0_player.posY - ent->y, D_800EC2A0_player.posZ - ent->z);
    // unkE is the distance that activates it, unk12 the message number, unk14 the message object index; in state 1 it reopens only when hit (contact) and unk10 is 0
    switch (e->state) {
    case 0:
        if (dist < e->unkE) {
            MessageObj_Activate_80071814(e->unk14, e->unk12);

            if ((u32) (D_800EC410_game.room - 0x5C) < 7U) {
                e->state = 3;
            } else {
                e->state = 1;
            }
        }
        break;
    case 1:
        if (dist < e->unkE && ent->contact >= 0 && e->unk10 == 0) {
            MessageObj_Activate_80071814(e->unk14, e->unk12);
            Effect_SpawnXYZ_80069944(0x112, ent->x, ent->y - 0xBE, ent->z);
        }
        break;
    case 2:
        break;
    case 3:
        if (e->unkE < dist) {
            e->state = 0;
        } else if (ent->contact >= 0) {
            MessageObj_Activate_80071814(e->unk14, e->unk12);
            Effect_SpawnXYZ_80069944(0x112, ent->x, ent->y - 0xBE, ent->z);
        }
        break;
    }

    return 0;
}
