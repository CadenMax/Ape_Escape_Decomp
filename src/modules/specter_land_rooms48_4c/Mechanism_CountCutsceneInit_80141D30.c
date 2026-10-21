#include "ctx.h"
#include "roommodel.h"

typedef struct Obj80141D30 {
    char unk0[0x2];
    s16 state;                          // 0x02 Mechanism.state
    char unk4[0x2];
    s16 unk6;
    u16 startState;                     // state the entry starts in
    char unkA[0x2];
    s16 model;                          // D_800B4E24_roomModels index hidden once progress byte 5 is 5
} Obj80141D30;

extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Mechanism_CountCutsceneInit_80141D30(Obj80141D30 *self) {
    s16 model;

    self->unk6 = 0;
    self->state = self->startState;

    if (Save_ProgressByte_8009648C(5) == 5) {
        model = self->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    return 0;
}
