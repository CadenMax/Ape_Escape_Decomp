#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern s16 D_80146BB0_boxer2Facing[];

void Boxing_ResetBoxerPositions_8010A298(void) {
    D_80146380_boxers[0].z = -0x80;
    D_80146380_boxers[0].slot = 0;
    D_80146380_boxers[0].x = 0;
    D_80146380_boxers[0].y = 0;
    D_80146380_boxers[0].facing = 0;
    D_80146380_boxers[1].slot = 1;
    D_80146380_boxers[1].x = 0;
    D_80146380_boxers[1].y = 0;

    if (D_80146380_boxers[1].id >= 0x14) {
        D_80146380_boxers[1].z = 0x78;
    } else {
        D_80146380_boxers[1].z = 0x80;
    }

    D_80146BB0_boxer2Facing[0] = 0x800;
}

s16 Boxing_AngleDiff_8010A2F4(s32 a, s32 b) {
    s32 r;

    b -= a;
    if (b & 0x800) {
        r = b | 0xF000;
    } else {
        r = b & 0xFFF;
    }

    return r;
}

s32 Boxing_NextScriptAnim_8010A31C(Boxer *o) {
    s16 v;

    v = *o->animScript++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->animScript += v;
            break;
        case 0x8100:
            o->animScript -= 2;
            return 1;
        case 0x8000:
            o->altBone2Index = v & 0xFF;
            break;
        }

        v = *o->animScript++;
    }

    o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[v];
    return 0;
}
