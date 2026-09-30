#include "ctx.h"

typedef struct Unk0 {
    char pad0[8];
    u16 unk8;
} Unk0;

typedef struct Scratch {
    u32 unk0[240];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    char pad3C8[0x2C];
    u8 unk3F4;
} Scratch;

extern struct Unk800EC060 {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
} D_800EC060_roomGrid;

// // Fills the scratchpad colour table with one colour (colour) for the model's colour count and sets +0x3C6 = arg1, clut offset +0x3C4 = clut, emit flags +0x3F4 = flags and the fog pair. Only caller Radar_UpdateGadget_80099E50 (flags 6).
void Model_SetFlatColour_80020A40(Unk0 **mdl, u16 arg1, u16 clut, u8 flags, u32 colour) {
    Scratch *s = (Scratch *)0x1F800000;
    s32 i;

    for (i = 0; i < (*mdl)->unk8; i++) {
        s->unk0[i] = colour;
    }
    s->unk3C6 = arg1;
    s->unk3C4 = clut;
    s->unk3F4 = flags;
    s->unk3C0 = D_800EC060_roomGrid.unk24;
    s->unk3C2 = D_800EC060_roomGrid.unk28;
}
