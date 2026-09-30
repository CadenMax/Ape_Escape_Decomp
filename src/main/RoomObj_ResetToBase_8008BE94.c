#include "ctx.h"
#include "roommodel.h"

typedef struct Arg0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 pad6[0x6];
    s16 unkC;
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0xA];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    s8 pad2A[0x8];
    s16 unk32;
} Arg0;

extern RoomModel *D_800B4E24_roomModels;

s32 RoomObj_ResetToBase_8008BE94(Arg0 *arg0) {
    s32 idx;

    arg0->unk18 = (arg0->unk18 & 0x8000) | 1;
    arg0->unk0 = arg0->unk24;
    arg0->unk2 = arg0->unk26;
    arg0->unk4 = arg0->unk28;
    idx = arg0->unkE;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posX = arg0->unk0;
        D_800B4E24_roomModels[arg0->unkE].posY = arg0->unk2;
        D_800B4E24_roomModels[arg0->unkE].posZ = arg0->unk4;
        D_800B4E24_roomModels[arg0->unkE].areaMask = 0xFFFF;
    }
    arg0->unk32 = 0;
    arg0->unkC = 0;
    return 0;
}
