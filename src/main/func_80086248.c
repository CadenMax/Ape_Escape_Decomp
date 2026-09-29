#include "ctx.h"

typedef struct {
    u8 pad[0x8128];
    u16 unk8128;
} StructEC410;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800BF730;

extern StructEC410 D_800EC410;
extern Struct800BF730 D_800BF730_sound;
extern u16 D_800BF740;

extern void Sound_StopAllSE_800A350C(s32);
extern void func_8002E540(s32);
extern void func_800A2720(s16, s16);

/* Stops all sound effects and sets the effect banks' volume: the options value
 * D_800BF740 in stage-related modes (9..0xD, 0x11..0x14, 0x17..0x19), else 0x7F. */
s32 func_80086248(void) {
    u16 var_s0;
    u16 mode;

    Sound_StopAllSE_800A350C(1);
    func_8002E540(0);
    mode = D_800EC410.unk8128;
    if (((u32) (mode - 0xA) < 4U) || ((u32) (mode - 0x11) < 4U) || ((u32) (mode - 0x17) < 3U) || (mode == 9)) {
        var_s0 = D_800BF740;
    } else {
        var_s0 = 0x7F;
    }
    if (D_800BF730_sound.unk0 >= 0) {
        func_800A2720(D_800BF730_sound.unk0, var_s0);
    }
    if (D_800BF730_sound.unk4 >= 0) {
        func_800A2720(D_800BF730_sound.unk4, var_s0);
    }
    return 0;
}
