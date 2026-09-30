#include "ctx.h"

typedef struct {
    s32 a;
    s32 b;
} __attribute__((packed)) UnalignedPair;

typedef struct {
    u8 pad[0x60];
    UnalignedPair unk60;
} StructEC2A0;

typedef struct {
    u8 pad0[4];
    UnalignedPair unk4;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
} Struct800F51E0;

extern StructEC2A0 D_800EC2A0_player;
extern Struct800F51E0 D_800F51E0_gadgets;

void Radar_ResetGadget_80099E00(void) {
    D_800F51E0_gadgets.unk4 = D_800EC2A0_player.unk60;
    D_800F51E0_gadgets.unkC = 0;
    D_800F51E0_gadgets.unk10 = 0;
    D_800F51E0_gadgets.unk14 = -1;
    D_800F51E0_gadgets.unk16 = -1;
    D_800F51E0_gadgets.unk18 = 0;
    D_800F51E0_gadgets.unk1C = 0;
}
