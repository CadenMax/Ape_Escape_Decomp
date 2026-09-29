#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    u16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct72E2C;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} ScratchA;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
} ScratchB;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    s32 unk0;
    char pad4[0x8128];
    u16 unk812C;
    u16 unk812E;
    char pad8130[0x170];
    s16 unk82A0;
} Struct800EC410;

typedef struct {
    char pad0[0x5E];
    u16 unk5E;
    char pad60[0x10];
    s32 unk70;
} Struct800EC2A0;

typedef struct {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800F5AE0;

extern Struct800EC410 D_800EC410;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800F5AE0 D_800F5AE0_rcCar;
extern Struct72E2C *D_800B2198;

extern void Player_SetState_80064268(s32 arg0);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void func_80011F6C(s32);
extern void func_8009954C(void);
extern void Player_Damage_8005E720(s32);

s32 func_80072E2C(Struct72E2C *arg0, s32 arg1, s32 arg2) {
    ScratchB *spB = (ScratchB *)0x1F8003F0;
    ScratchA *spA = (ScratchA *)0x1F8000F0;
    Vec3s sp10;
    s32 temp;
    s32 y;
    s32 dy;
    u16 var_a1;

    D_800EC410.unk82A0 = 1;
    temp = func_80043420(arg0->unk0, (arg0->unk4 + arg0->unk10) - ((s16)arg0->unk22 / 2), arg0->unk8);
    spA->unkC = temp;
    y = arg0->unk4;
    dy = arg0->unk10;
    if (temp < y + dy) {
        arg0->unk10 = temp - y;
        arg0->unk4 = spA->unkC;
    } else {
        arg0->unk4 = y + (dy + arg2);
    }

    if (arg0->unk4 - D_800B2198->unk4 < -0xFF) {
        arg0->unk0 = D_800B2198->unk0;
        arg0->unk4 = D_800B2198->unk4;
        arg0->unk8 = D_800B2198->unk8;
        arg0->unk14 = 0;
        arg0->unkC = 0;
        arg0->unk10 = D_800B2198->unk10;
        if (arg1 == 1) {
            var_a1 = 0;
            if (spB->unk0 == arg1) {
                var_a1 = spB->unk4 & 0xFF;
            }
            if (arg0->unk2C != 0 && (D_800EC2A0_player.unk70 & 0xF0) != 0xE0 &&
                D_800EC2A0_player.unk5E != 0x23 && D_800EC2A0_player.unk5E != 0x4A &&
                D_800EC2A0_player.unk5E != 0x2D && var_a1 != 0x24 && var_a1 != 0x25 &&
                D_800EC410.unk812E != 0x44) {
                if (D_800EC410.unk812C != 0x20) {
                    Player_Damage_8005E720(5);
                } else {
                    Player_SetState_80064268(0x22);
                    if (D_800EC410.unk0 & 1) {
                        func_80011F6C(0xD);
                    } else {
                        func_80011F6C(0xF);
                    }
                }
            }
        } else if (arg1 == 2) {
            func_8009954C();
            Sound_PlaySE_800878D0(0x79);
            sp10.x = D_800F5AE0_rcCar.unk24;
            sp10.y = D_800F5AE0_rcCar.unk28;
            sp10.z = D_800F5AE0_rcCar.unk2C;
            Effect_Spawn_80069918(0x102, &sp10);
        }
    }
    return 0;
}

/* PAL runtime evidence (Fossil Field, 2026-09-10): a write watchpoint at
 * 0x800EC2C8 reached this function with s0=0x800EC2C4. The idle control hit
 * 0x80072EE0 (the spA->unkC assignment); an R1 jump also hit 0x80072EEC
 * (the y + dy + arg2 assignment). This supports a vertical-position role
 * for this invocation, not a name for the whole function or every caller.
 * See experiments/runtime/README.md and its recorded jump evidence.
 */
