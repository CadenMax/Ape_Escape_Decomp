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

s32 RoomObj_ResetToBase_8008BE94(Arg0 *obj) {
    s32 idx;

    obj->unk18 = (obj->unk18 & 0x8000) | 1;
    obj->unk0 = obj->unk24;
    obj->unk2 = obj->unk26;
    obj->unk4 = obj->unk28;
    idx = obj->unkE;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posX = obj->unk0;
        D_800B4E24_roomModels[obj->unkE].posY = obj->unk2;
        D_800B4E24_roomModels[obj->unkE].posZ = obj->unk4;
        D_800B4E24_roomModels[obj->unkE].areaMask = 0xFFFF;
    }
    obj->unk32 = 0;
    obj->unkC = 0;
    return 0;
}
