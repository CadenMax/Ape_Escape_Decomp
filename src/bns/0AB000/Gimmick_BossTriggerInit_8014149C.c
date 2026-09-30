#include "ctx.h"

typedef struct Unk8014149C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
} Unk8014149C;

extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_BossTriggerInit_8014149C(Unk8014149C *arg0) {
    s16 temp;

    arg0->unk2 = arg0->unk8;
    arg0->unk6 = 0;
    temp = arg0->unk2;
    if (temp == 5) {
        if (Save_ProgressByte_8009648C(3) != temp) {
            arg0->unk2 = 2;
        }
    }
    return 0;
}
