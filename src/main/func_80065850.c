#include "ctx.h"

typedef struct {
    u8 pad[0x60];
    SVECTOR current;
    u8 pad68[8];
    u32 flags;
    u8 pad74[8];
    s32 unk7C;
    SVECTOR saved;
    u8 pad88[0x6A];
    s8 mode;
    u8 padF3[0x45];
    u16 status;
} State;

typedef struct {
    u8 pad[0x10];
    s32 unk10;
    u8 pad14[4];
    s16 unk18, unk1A;
} OtherState;

extern State D_800EC2A0_player;
extern OtherState D_800F5290;
extern u8 D_800E69D6;
extern void Gadget_StopSounds_8007A1E0(s32);
extern void func_8006B8A8(void);
extern void func_8004B530(void);
extern void func_80099E00(void);

s32 func_80065850(void) {
    if ((D_800EC2A0_player.flags & 0xF0) == 0xC0 ||
        (D_800EC2A0_player.flags & 0xF0) == 0xE0)
        return 0;

    if ((D_800EC2A0_player.status >> 12) == 1 && !(D_800EC2A0_player.status & 15)) {
        Gadget_StopSounds_8007A1E0(D_800EC2A0_player.mode);
        D_800F5290.unk10 = 0;
        D_800EC2A0_player.unk7C = 0;
        D_800EC2A0_player.saved = D_800EC2A0_player.current;
        func_8006B8A8();
        D_800F5290.unk18 = -1;
        D_800F5290.unk1A = -1;
        if (D_800E69D6 == 1)
            func_8004B530();
        if (D_800EC2A0_player.mode == 2)
            func_80099E00();
        return 1;
    }
    return 0;
}
