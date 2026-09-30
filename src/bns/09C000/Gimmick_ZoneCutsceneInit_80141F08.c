#include "ctx.h"
#include "roommodel.h"

typedef struct Entity {
    char unk0[0x2];
    s16 unk2;
    char unk4[0x2];
    s16 unk6;
    u16 unk8;
    char unkA[0x2];
    s16 unkC;
} Entity;

extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_ZoneCutsceneInit_80141F08(Entity *self) {
    s16 mdl;

    self->unk6 = 0;
    self->unk2 = self->unk8;
    if (Save_ProgressByte_8009648C(5) == 5) {
        mdl = self->unkC;
        if (mdl >= 0) {
            D_800B4E24_roomModels[mdl].areaMask = 0;
        }
    }
    return 0;
}
