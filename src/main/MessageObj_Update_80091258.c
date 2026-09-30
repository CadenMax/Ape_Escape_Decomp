#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void MessageObj_Activate_80071814(s32 arg0, s32 arg1);
extern void Effect_SpawnXYZ_80069944(s32 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 MessageObj_Update_80091258(SpawnEntry *arg0) {
    RoomObj *ent;
    s32 angle;
    u8 mode;

    mode = D_800EC410_game.exitReason.b;
    if (mode == 0x17 || mode == 7 || mode == 0x15) {
        return 0;
    }

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    angle = Vec_Length_80046638(D_800EC2A0_player.posX - ent->x, D_800EC2A0_player.posY - ent->y, D_800EC2A0_player.posZ - ent->z);
    switch (arg0->state) {
    case 0:
        if (angle < arg0->unkE) {
            MessageObj_Activate_80071814(arg0->unk14, arg0->unk12);
            if ((u32) (D_800EC410_game.room - 0x5C) < 7U) {
                arg0->state = 3;
            } else {
                arg0->state = 1;
            }
        }
        break;
    case 1:
        if (angle < arg0->unkE && ent->contact >= 0 && arg0->unk10 == 0) {
            MessageObj_Activate_80071814(arg0->unk14, arg0->unk12);
            Effect_SpawnXYZ_80069944(0x112, ent->x, ent->y - 0xBE, ent->z);
        }
        break;
    case 2:
        break;
    case 3:
        if (arg0->unkE < angle) {
            arg0->state = 0;
        } else if (ent->contact >= 0) {
            MessageObj_Activate_80071814(arg0->unk14, arg0->unk12);
            Effect_SpawnXYZ_80069944(0x112, ent->x, ent->y - 0xBE, ent->z);
        }
        break;
    }
    return 0;
}
