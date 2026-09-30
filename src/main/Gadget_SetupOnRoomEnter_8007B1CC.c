#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x88];
    s8 unk88;
    s8 unk89;
    s8 unk8A;
    s8 unk8B;
    u8 pad8C[0xA4 - 0x8C];
    s32 unkA4;
} State;

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
} Cur;

extern Game D_800EC410_game;
extern State D_800F51E0_gadgets;
extern Cur D_800F5290;
extern s8 D_800EC392_heldGadget;
extern u8 D_800F5283;
extern void Gadget_SaveLoadout_8007CA38(void);
extern void Gadget_RestoreLoadout_8007CA70(void);
extern s32 Gadget_PresetForRoom_8007B024(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void Hud_ResetGadgetCursor_80081A10(void);

void Gadget_SetupOnRoomEnter_8007B1CC(void) {
    s32 r;

    r = D_800EC392_heldGadget;
    switch (D_800EC410_game.exitReason.b) {
    case 0:
    case 7:
    case 8:
        r = 0;
        D_800F51E0_gadgets.unk89 = -1;
        D_800F51E0_gadgets.unk8A = -1;
        D_800F51E0_gadgets.unk8B = 1;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unkA4 = 3;
        Gadget_SaveLoadout_8007CA38();
        break;
    case 1:
        switch (D_800EC410_game.stageKind) {
        case 14:
            r = Gadget_PresetForRoom_8007B024(r);
            break;
        case 15:
            r = Gadget_PresetForRoom_8007B024(r);
            break;
        case 3:
            Gadget_SaveLoadout_8007CA38();
            D_800F51E0_gadgets.unk88 = -1;
            D_800F51E0_gadgets.unk89 = -1;
            D_800F51E0_gadgets.unk8A = -1;
            if (D_800EC410_game.room == 19) {
                D_800F51E0_gadgets.unk8B = -1;
                r = 9;
            } else {
                D_800F51E0_gadgets.unk8B = 6;
                r = 6;
            }
            break;
        }
        break;
    case 2:
        if (D_800EC410_game.room == 90 && D_800EC410_game.entrance != 0) {
            Gadget_RestoreLoadout_8007CA70();
            r = D_800EC392_heldGadget;
        } else if (D_800EC410_game.room >= 92 && D_800EC410_game.room < 99) {
            r = Gadget_PresetForRoom_8007B024(r);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    D_800EC392_heldGadget = 9;
    D_800F5290.unk18 = -1;
    D_800F5290.unk1A = -1;
    D_800F5283 = 1;
    Gadget_Switch_8007ACC4(r, -1);
    Hud_ResetGadgetCursor_80081A10();
}
