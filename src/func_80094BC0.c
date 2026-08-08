#include "ctx.h"

typedef struct Struct80094BC0 {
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
} Struct80094BC0;

typedef struct Struct800EC410 {
    u8 pad[0x8228];
    Struct80094BC0 *unk8228;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern s16 D_800EC2F8[];

s32 func_80094BC0(s32 arg0);

s32 func_80094BC0(s32 arg0) {
    Struct80094BC0 *temp;

    if (arg0 < 0) {
        return 0;
    }
    temp = &D_800EC410.unk8228[arg0];
    temp->unk2 = 0;
    temp->unk6 = (D_800EC2F8[0] == temp->unk4);
    if (temp->unk0 != 0xB) {
        return 0;
    }
    if (temp->unkA < 0) {
        return 0;
    }
    func_80094BC0(temp->unkA);
    return 0;
}
