#include "ctx.h"

typedef u32 Sub4;

typedef struct {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u16 unk16;
} StructBBDF4;

typedef struct {
    u8 unk0[0x144];
    s32 unk144;
    u8 unk148;
    u8 unk149;
    u8 unk14A;
    u8 unk14B;
} StructBBD10;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Struct8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct25C80;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} StructE3950;

typedef struct {
    s32 unk0[8];
    s32 unk20;
} StructF4E70;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern StructBBDF4 D_800BBDF4[];
extern u8 D_800E3994[];
extern StructF4E70 D_800F4E70;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32 arg0);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern u8 *Mem_Smalloc_8008C17C();
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, void *arg3);
extern void Camera_EndRadarView_80048768(void);
extern s32 MsgWin_IsOpen_8008E01C(void);
extern void MsgWin_Open_8008DFCC(void);
extern s32 func_80025D84(Struct10 *);
extern void func_80025C80(s32, Struct25C80 *);
extern void Camera_ExitLook_80048450(void);

// Triggered by gimmick MessageObj_Update_80091258 when Spike comes near/touches it. Types 0/1: allocates 0x800 bytes, reads CD file 0x14 + arg1 (Cd_FilePos_80012C0C/Cd_Queue_80012360), Game_Transition(3), Player_SetMode(0xB) (freeze), plays the model's 0x1D-frame animation. Type 2: spawns three func_80083B78(1, …) items 0x140 above it (90-frame cooldown). SE 0xF. Probably the in-level hint objects; not confirmed.
void func_80071814(s32 arg0, s32 arg1) {
    Struct8 sp10;
    Struct25C80 sp18;
    Struct10 sp28;
    Vec3s sp40;
    StructBBDF4 *e;
    StructBBD10 *g;
    StructE3950 *h;

    e = &D_800BBDF4[arg0];
    switch (e->unk0) {
    case 0:
    case 1:
        if (e->unk16 == 1) {
            return;
        }
        if (MsgWin_IsOpen_8008E01C() != 0) {
            return;
        }
        g = (StructBBD10 *)((u8 *)D_800BBDF4 - 0xE4);
        MsgWin_Open_8008DFCC();
        e->unk16 = 1;
        e->unk14 = 0x1D;
        g->unk144 = (s32)Mem_Smalloc_8008C17C(0x800);
        g->unk14A = 0;
        Cd_FilePos_80012C0C(&sp28, 0x14);
        func_80025C80(func_80025D84(&sp28) + arg1, &sp18);
        sp10.unk0 = 0x80;
        Cd_Queue_80012360(0xE, &sp10, D_800E3994, 0);
        sp18.unk4 = g->unk144;
        sp18.unk8 = 1;
        Cd_Queue_80012360(2, &sp18, D_800E3994, 0);
        Cd_Queue_80012360(0x20, &sp18, D_800E3994, (u8 *)D_800BBDF4 + 0x66);
        g->unk149 = 1;
        Game_Transition_8005D130(3, 0, 0);
        h = (StructE3950 *)((u8 *)D_800E3994 - 0x44);
        h->unk8 = 0;
        h->unk10 = -1;
        Player_SetMode_8007B3D4(0xB);
        D_800F4E70.unk20 &= ~0x10;
        Camera_ExitLook_80048450();
        Camera_EndRadarView_80048768();
        break;
    case 2:
        if (e->unk16 != 0) {
            return;
        }
        if (e->unkA > 0) {
            return;
        }
        e->unk16 = 1;
        e->unk14 = 0x3A;
        e->unkA = 0x5A;
        sp40.x = e->unk4;
        sp40.y = e->unk6 - 0x140;
        sp40.z = e->unk8;
        Items_Drop_80083B78(1, &sp40, 3, 0);
        Items_Drop_80083B78(1, &sp40, 3, 0);
        Items_Drop_80083B78(1, &sp40, 3, 0);
        break;
    default:
        return;
    }
    Sound_PlaySE_800878D0(0xF);
}
