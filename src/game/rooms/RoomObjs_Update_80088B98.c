#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomObj *D_800B3400_roomObjScratch;
extern void (*D_800B3404_roomObjHandlers[])(RoomObj *, s16);
extern s32 D_800B3440_roomObjIdx;
extern s32 RoomObj_RunLinks_8008B8D8(RoomObj *, s16);

s32 RoomObjs_Update_80088B98(void) {
    s32 i;
    u8 k;

    if (D_800EC410_game.freezeFlags & 8) {
        return 0;
    }

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        D_800B3440_roomObjIdx = i;

        if ((D_800EC410_game.roomObjs[i].flags & 0xF) == 3) {
            continue;
        }

        if ((D_800EC410_game.roomObjs[i].flags & 0xF) == 1) {
            if (D_800EC410_game.roomObjs[i].link >= 0) {
                RoomObj_RunLinks_8008B8D8(&D_800EC410_game.roomObjs[i], i);
            }

            continue;
        }

        *D_800B3400_roomObjScratch = D_800EC410_game.roomObjs[i];
        k = D_800B3400_roomObjScratch->kind;
        if (k < 2) {
            D_800EC410_game.floorIgnoreObj = i;
        }

        D_800B3404_roomObjHandlers[k](D_800B3400_roomObjScratch, i);
        RoomObj_RunLinks_8008B8D8(D_800B3400_roomObjScratch, i);
        D_800EC410_game.roomObjs[i] = *D_800B3400_roomObjScratch;
    }

    return 0;
}
