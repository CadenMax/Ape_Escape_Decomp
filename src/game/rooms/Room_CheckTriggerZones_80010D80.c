#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Zone {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    u32 r;
    s32 hx;
    s32 hy;
    s32 hz;
    s32 room;                           // destination room
    s32 entrance;                       // entrance in the destination room
} Zone;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

extern void Game_Transition_8005D130(s32, s32, s32);
extern u32 Vec_Length_80046638(s32, s32, s32);

#define ABSDIFF(a, b) (((a) - (b)) < 0 ? ((b) - (a)) : ((a) - (b)))

s32 Room_CheckTriggerZones_80010D80(s32 mode) {
    Zone *z;
    Zone *zones;
    s32 i;
    u32 d;
    s32 zx, zy, zz;

    if (D_800EC410_game.triggerZones == 0) {
        return -1;
    }

    if (D_800EC410_game.gameMode == 0x24) {
        return -1;
    }

    zones = D_800EC410_game.triggerZones;
    // dead store (the loop sets z first); it changes the register allocation; needed for the byte match
    z = zones;

    for (i = 0; i < D_800EC410_game.triggerZoneCount; i++) {
        z = zones + i;

        if (mode == 0) {
            if (z->type == 2 && D_800EC410_game.gameMode == 0x11) {
                if (ABSDIFF(D_800EC2A0_player.posX, z->x) < z->hx && ABSDIFF(D_800EC2A0_player.posY, z->y) < z->hy &&
                    ABSDIFF(D_800EC2A0_player.posZ, z->z) < z->hz) {
                    Game_Transition_8005D130(0x16, D_800EC410_game.room, D_800EC410_game.entrance);
                    return -1;
                }
            } else {
                zx = z->x;
                zy = z->y;
                zz = z->z;
                d = Vec_Length_80046638(D_800EC2A0_player.posX - zx, D_800EC2A0_player.posY - zy, D_800EC2A0_player.posZ - zz);
            }

            if (d < z->r) {
                return (z->room << 8) | z->entrance;
            }
        } else if (z->type == 0) {
            zx = z->x;
                zy = z->y;
                zz = z->z;
                d = Vec_Length_80046638(D_800EC2A0_player.posX - zx, D_800EC2A0_player.posY - zy, D_800EC2A0_player.posZ - zz);
            if (d < z->hx) {
                return (z->room << 8) | z->entrance;
            }
        } else if (z->type == 3) {
            return -1;
        } else if (ABSDIFF(D_800EC2A0_player.posX, z->x) < z->hx && ABSDIFF(D_800EC2A0_player.posY, z->y) < z->hy &&
                   ABSDIFF(D_800EC2A0_player.posZ, z->z) < z->hz) {
            if (z->type == 4) {
                Game_Transition_8005D130(0x1B, D_800EC410_game.room, D_800EC410_game.entrance);
                return -1;
            }

            return (z->room << 8) | z->entrance;
        }
    }

    return -1;
}
