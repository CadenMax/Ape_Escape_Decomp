#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern RoomObj *D_800B3400;
extern void (*D_800B3404[])(RoomObj *, s16);
extern s32 D_800B3440;
extern s32 RoomObj_RunLinks_8008B8D8(RoomObj *, s16);

s32 RoomObjs_Update_80088B98(void) {
    s32 i;
    u8 k;

    if (D_800EC410.freezeFlags & 8) {
        return 0;
    }
    for (i = D_800EC410.roomObjCount - 1; i >= 0; i--) {
        D_800B3440 = i;
        if ((D_800EC410.roomObjs[i].flags & 0xF) == 3) {
            continue;
        }
        if ((D_800EC410.roomObjs[i].flags & 0xF) == 1) {
            if (D_800EC410.roomObjs[i].link >= 0) {
                RoomObj_RunLinks_8008B8D8(&D_800EC410.roomObjs[i], i);
            }
            continue;
        }
        *D_800B3400 = D_800EC410.roomObjs[i];
        k = D_800B3400->kind;
        if (k < 2) {
            D_800EC410.floorIgnoreObj = i;
        }
        D_800B3404[k](D_800B3400, i);
        RoomObj_RunLinks_8008B8D8(D_800B3400, i);
        D_800EC410.roomObjs[i] = *D_800B3400;
    }
    return 0;
}
