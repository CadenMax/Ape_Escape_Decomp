#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 pad0[0x12E];
    u16 room;                           // Game.room (D_800F4410_gameHi = D_800EC410_game + 0x8000, so +0x812E)
} Unk800F4410;

extern Monkey *D_800B4DC8_curMonkey;
extern Monkey *D_800E55B0_nearMonkeys[];
extern Unk800F4410 D_800F4410_gameHi;
extern u8 D_800AEC38_monkeyIdDebug;
extern u32 D_800AEC40_monkeyClock;
extern SVECTOR D_800F4BF0_boneAngles[];
extern u8 D_800A4C9C_strFmtD[];

extern s32 Monkey_IsOffscreen_80039404(void);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(void *, s32);
extern void Monkey_SelectLOD_8003A35C(void);
extern void Anim_SampleTable_80014E54(void);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void Monkey_Draw_80039EF4(void);

// Per-frame update of the near monkeys (D_800E55B0_nearMonkeys): LOD choice
// every third frame, animation sampling (Anim_SampleTable_80014E54, skipped for actions 0x1E / 0x20),
// shadow (Shadow_Draw_8001F624) and Monkey_Draw. With the debug flag D_800AEC38_monkeyIdDebug == 2 it
// also prints each monkey's id (+0x7C) at its screen position (+0x80/+0x82).
void Monkeys_UpdateNear_80042B88(void) {
    Monkey *m;
    s16 i;

    for (i = 0; i < 4; i++) {
        D_800B4DC8_curMonkey = m = D_800E55B0_nearMonkeys[i];
        if (((m->flags.w & 0x40030000) == 0x40020000 && (m->popStep > 0 || m->popStep >= m->actionLen)) ||
            (s32)m->flags.w < 0 || (m->edgeFlags & 0x4000) || m == 0 || m->state == 2 || Monkey_IsOffscreen_80039404() != 0) {
            if (D_800F4410_gameHi.room == 0x24 && D_800B4DC8_curMonkey->loopSnd1 != -1) {
                Sound_StopLoop_800881A8(0x602D, D_800B4DC8_curMonkey->loopSnd1);
                D_800B4DC8_curMonkey->loopSnd1 = -1;
            }
        } else {
            if (D_800AEC38_monkeyIdDebug == 2) {
                DebugText_SetPos_8008C4A0(D_800B4DC8_curMonkey->screenX, D_800B4DC8_curMonkey->screenY);
                DebugText_PrintfForced_8008CCDC(D_800A4C9C_strFmtD, D_800B4DC8_curMonkey->id);
            }

            if ((D_800AEC40_monkeyClock + D_800B4DC8_curMonkey->nearSlot) % 3 == 0) {
                Monkey_SelectLOD_8003A35C();
            }

            m = D_800B4DC8_curMonkey;
            if (m->action == 0x1E || m->action == 0x20) {
                D_800F4BF0_boneAngles[0].vx = 0;
                D_800F4BF0_boneAngles[0].vy = 0;
                D_800F4BF0_boneAngles[0].vz = 0;
                D_800F4BF0_boneAngles[1].vx = 0;
                D_800F4BF0_boneAngles[1].vz = 0;
                D_800F4BF0_boneAngles[2].vx = 0;
                D_800F4BF0_boneAngles[2].vz = 0;
                D_800F4BF0_boneAngles[1].vy = -D_800AEC40_monkeyClock * 80;
                D_800F4BF0_boneAngles[2].vy = D_800AEC40_monkeyClock * 400;
            } else {
                Anim_SampleTable_80014E54();
            }

            if ((u16)D_800B4DC8_curMonkey->shadowSize != 0) {
                Shadow_Draw_8001F624(&D_800B4DC8_curMonkey->posX,
                              Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ),
                              (u16)D_800B4DC8_curMonkey->shadowSize, *(s32 *)0x1F8003FC);
            }

            Monkey_Draw_80039EF4();
        }
    }
}
