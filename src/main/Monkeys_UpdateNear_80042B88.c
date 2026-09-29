#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x78 - 0x30];
    u8 unk78;
    u8 pad79;
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 pad7D[3];
    s16 unk80;
    s16 unk82;
    u8 pad84[0xF0 - 0x84];
    s16 unkF0;
    u8 padF2[0x128 - 0xF2];
    u16 unk128;
    u8 pad12A[0x160 - 0x12A];
    s32 unk160;
    u8 pad164[0x168 - 0x164];
    u16 unk168;
    u8 pad16A[0x228 - 0x16A];
    s32 unk228;
    u8 pad22C[0x248 - 0x22C];
    s32 unk248;
} Monkey;

typedef struct {
    u8 pad0[0x12E];
    u16 unk12E;
} Unk800F4410;

extern Monkey *D_800B4DC8_curMonkey;
extern Monkey *D_800E55B0_nearMonkeys[];
extern Unk800F4410 D_800F4410;
extern u8 D_800AEC38;
extern u32 D_800AEC40;
extern SVECTOR D_800F4BF0[];
extern u8 D_800A4C9C[];

extern s32 func_80039404(void);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void func_8008C4A0(s32, s32);
extern void func_8008CCDC(void *, s32);
extern void Monkey_SelectLOD_8003A35C(void);
extern void func_80014E54(void);
extern s32 func_80043420(s32, s32, s32);
extern void func_8001F624(s32 *, s32, s32, s32);
extern void Monkey_Draw_80039EF4(void);

/* Per-frame update of the near monkeys (D_800E55B0_nearMonkeys): LOD choice
 * every third frame, movement (func_80014E54, skipped for actions 0x1E / 0x20),
 * shadow (func_8001F624) and Monkey_Draw. With the debug flag D_800AEC38 == 2 it
 * also prints each monkey's id (+0x7C) at its screen position (+0x80/+0x82). */
void Monkeys_UpdateNear_80042B88(void) {
    Monkey *m;
    s16 i;

    for (i = 0; i < 4; i++) {
        D_800B4DC8_curMonkey = m = D_800E55B0_nearMonkeys[i];
        if (((m->unk248 & 0x40030000) == 0x40020000 && (m->unkF0 > 0 || m->unkF0 >= m->unk128)) ||
            m->unk248 < 0 || (m->unk228 & 0x4000) || m == 0 || m->unk7A == 2 || func_80039404() != 0) {
            if (D_800F4410.unk12E == 0x24 && D_800B4DC8_curMonkey->unk160 != -1) {
                Sound_StopLoop_800881A8(0x602D, D_800B4DC8_curMonkey->unk160);
                D_800B4DC8_curMonkey->unk160 = -1;
            }
        } else {
            if (D_800AEC38 == 2) {
                func_8008C4A0(D_800B4DC8_curMonkey->unk80, D_800B4DC8_curMonkey->unk82);
                func_8008CCDC(D_800A4C9C, D_800B4DC8_curMonkey->unk7C);
            }
            if ((D_800AEC40 + D_800B4DC8_curMonkey->unk7B) % 3 == 0) {
                Monkey_SelectLOD_8003A35C();
            }
            m = D_800B4DC8_curMonkey;
            if (m->unk78 == 0x1E || m->unk78 == 0x20) {
                D_800F4BF0[0].vx = 0;
                D_800F4BF0[0].vy = 0;
                D_800F4BF0[0].vz = 0;
                D_800F4BF0[1].vx = 0;
                D_800F4BF0[1].vz = 0;
                D_800F4BF0[2].vx = 0;
                D_800F4BF0[2].vz = 0;
                D_800F4BF0[1].vy = -D_800AEC40 * 80;
                D_800F4BF0[2].vy = D_800AEC40 * 400;
            } else {
                func_80014E54();
            }
            if (D_800B4DC8_curMonkey->unk168 != 0) {
                func_8001F624(&D_800B4DC8_curMonkey->unk24,
                              func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C),
                              D_800B4DC8_curMonkey->unk168, *(s32 *)0x1F8003FC);
            }
            Monkey_Draw_80039EF4();
        }
    }
}
