#include "ctx.h"

typedef struct UnkEC410 {
    u32 unk0;
    u8 pad4[0x8154];
    u16 unk8158;
} UnkEC410;

typedef struct UnkB4E30 {
    u8 pad0[0x86];
    s16 unk86;
} UnkB4E30;

extern s16 D_800EC388;
extern UnkEC410 D_800EC410;
extern UnkB4E30 *D_800B4E30;

extern s32 func_8009B880(void);
extern void func_80067C68(s32);

void func_80067B50(void) {
    s32 var_s0;
    u32 temp;

    var_s0 = -1;
    if (func_8009B880() == 1) {
        var_s0 = 0;
    } else if (D_800EC388 <= 0) {
        var_s0 = 1;
    } else if ((D_800EC410.unk8158 == 0xA) && (D_800B4E30->unk86 == 7)) {
        var_s0 = 2;
    }

    if (var_s0 < 0) {
        temp = D_800EC410.unk0;
        switch (temp - ((temp / 120) * 120)) {
        case 0:
            var_s0 = 0;
            break;
        case 0x76:
            var_s0 = 1;
            break;
        case 0x72:
            var_s0 = 1;
            break;
        case 0x74:
            var_s0 = 2;
            break;
        }
    }

    if (var_s0 >= 0) {
        func_80067C68(var_s0);
    }
}
