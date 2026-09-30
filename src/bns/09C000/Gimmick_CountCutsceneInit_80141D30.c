#include "ctx.h"
#include "roommodel.h"

typedef struct Obj80141D30 {
    char unk0[0x2];
    s16 unk2;
    char unk4[0x2];
    s16 unk6;
    u16 unk8;
    char unkA[0x2];
    s16 unkC;
} Obj80141D30;

extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_CountCutsceneInit_80141D30(Obj80141D30 *arg0) {
    s16 temp;

    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    if (Save_ProgressByte_8009648C(5) == 5) {
        temp = arg0->unkC;
        if (temp >= 0) {
            D_800B4E24_roomModels[temp].areaMask = 0;
        }
    }
    return 0;
}
