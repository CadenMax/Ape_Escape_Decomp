#include "ctx.h"
#include "roommodel.h"

typedef struct SubB {
    s8 pad0[4];
    s16 unk4;
    s8 pad6[18];
} SubB;

typedef struct SubC {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[8];
    u16 unk18;
    s8 pad1A[0x1E];
} SubC;

typedef struct BigStruct {
    s8 pad0[0x214];
    SubC *unk214;
    s8 pad218[0x10];
    SubB *unk228;
} BigStruct;

typedef struct ArgStruct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[7];
} ArgStruct;

extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;
extern BigStruct D_800F4410_gameHi;

s32 Gimmick_StepHideUpdate_801413D8(ArgStruct *arg0) {
    s32 i;
    SubC *c;
    SubB *b;
    s16 idx;
    s32 id;

    id = arg0->unk4;
    if ((arg0->unk2 == 0) && (D_800EC2F8_playerFloorObj == id)) {
        for (i = 0; i < 7; i++) {
            idx = arg0->unk8[i];
            if (idx < 0) {
                break;
            }
            b = D_800F4410_gameHi.unk228 + idx;
            c = D_800F4410_gameHi.unk214 + b->unk4;
            if (c->unkE >= 0) {
                D_800B4E24_roomModels[c->unkE].areaMask = 0;
            }
            c->unk18 = (c->unk18 & 0xFFF1) | 0x8001;
        }
        arg0->unk2 = 1;
    }
    return 0;
}
