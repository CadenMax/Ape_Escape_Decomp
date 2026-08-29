#include "ctx.h"

typedef struct Struct8013D8BC {
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2C[0x60];
    u16 unk8C;
} Struct8013D8BC;

extern s32 D_800EC2C8;
extern s32 func_800567D8(Struct8013D8BC *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_80055390(Struct8013D8BC *arg0, s32 arg1);

s32 func_8013D8BC(Struct8013D8BC *arg0) {
    s32 diff;

    if (func_800567D8(arg0, 0x5A, 0xB50, 0x400) != 0) {
        if (func_800567D8(arg0, 0x5A, 0xB50, 0x100) == 0) {
            diff = D_800EC2C8 - arg0->unk28;
            if (diff < 0) {
                diff = arg0->unk28 - D_800EC2C8;
            }
            if (diff < 0x401) {
                if ((arg0->unk8C != 0) || (func_80055390(arg0, 0) == 0)) {
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
