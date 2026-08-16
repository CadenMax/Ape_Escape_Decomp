#include "ctx.h"

typedef struct Struct80094B28 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Struct80094B28;

typedef struct Struct800EC410 {
    u8 pad[0x8228];
    Struct80094B28 *unk8228;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern s16 D_800EC2F8[];

s32 func_80094B28(s32 arg0) {
    Struct80094B28 *temp;
    s32 ret;

    if (arg0 >= 0) {
        temp = &D_800EC410.unk8228[arg0];
        if (temp->unk4 == D_800EC2F8[0]) {
            return 1;
        }
        if (temp->unk0 == 0xB) {
            if (temp->unkA >= 0) {
                ret = func_80094B28(temp->unkA);
                if (ret != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
