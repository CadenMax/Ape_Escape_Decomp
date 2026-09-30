#include "ctx.h"
#include "player.h"

typedef union U24 {
    s32 w;
    u16 h;
} U24;

typedef struct Entity {
    u8 unk00[0x24];
    U24 unk24;
    u8 unk28[0x4];
    U24 unk2C;
} Entity;

extern Player D_800EC2A0_player;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 func_800565E4(Entity *, s32, s32, s32, s32);

s32 func_8013E044(Entity *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (Player_WithinXZ_80057114(arg0->unk24.w, arg0->unk2C.w, 0x1200) != 0) {
        var_s0 = func_800565E4(arg0, 0x5A, 0xB50,
                               (s16) (D_800EC2A0_player.posX - arg0->unk24.h),
                               (s16) (D_800EC2A0_player.posZ - arg0->unk2C.h)) != 0;
    }
    return var_s0;
}
