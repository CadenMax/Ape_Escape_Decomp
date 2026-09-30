#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 state;
    s16 id;
    s16 y;
    s16 unk8;
    s16 velUp;
    s16 unkC;
    s16 velDown;
} Ent;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, void *, s32);
extern void GreatWall_RaiseTiltApply_8014019C(Ent *);

s32 Gimmick_RaiseTiltUpdate_801400B8(Ent *arg0) {
    u8 *sp;
    s16 st;

    sp = (u8 *)D_800EC410_game.roomObjs + arg0->id * 0x38;
    st = arg0->state;
    if (st != 2) {
        if ((st < 3) || (st == 4) || (st != 5)) {
            goto end;
        }
        arg0->y += arg0->velUp;
        if (arg0->y >= 0x4AB) {
            arg0->y = 0x4AA;
            arg0->state = 2;
            Sound_PlaySEAt_80087AF8(0xB1, sp, 2);
        }
    } else {
        arg0->y -= arg0->velDown;
        if (arg0->y < 0) {
            arg0->y = 0;
            arg0->state = 4;
        }
    }
    GreatWall_RaiseTiltApply_8014019C(arg0);
end:
    return 0;
}
