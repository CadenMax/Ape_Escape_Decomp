#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type4F_Init_8013EA8C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type4F_CheckHitMount_8013EA38(Zako *);
extern void ZakoAI_Type4F_Explode_8013E994(Zako *);
extern void ZakoAI_Type4F_SpawnFuseSpark_8013E7D8(Zako *);
extern void ZakoAI_Type4F_KnockBack_8013EB8C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type4F_KillUnlessMountState1_8013EBE8(Zako *, Zako *);
extern void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *, Zako *);
extern void ZakoAI_Type4F_Bounce_8013E82C(Zako *);
extern s32 rcos(s32);
extern s32 rsin(s32);

// The bomb the type 0x30 rider throws; Spike can knock it back (contact kind 0xB) into the type 0x01 mount's body box
// (contact kind 5). The help text (PAL .bin 0x2C24D5) says to hit the bombs back at the Triceratops; type 0x01 is that
// Triceratops: seen in PCSX-Redux in room 0x05, with this bomb as a black round bomb with a lit fuse that explodes
// (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv; room 0x05's .ZED is 01 30 4F 4F 4F).
void ZakoAI_Type4F_Update_8013EC54(Zako *z) {
    Zako *thrower;
    s16 ang;
    s32 rem;
    u8 count;

    thrower = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type4F_Init_8013EA8C(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        ZakoAI_Type4F_CheckHitMount_8013EA38(z);
        z->hitFlash = 0;
        return;
    }

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= 0xFFEFFFFF;
        ZakoAI_Type4F_Explode_8013E994(z);
    }

    ZakoAI_Type4F_SpawnFuseSpark_8013E7D8(z);
    ZakoAI_Type4F_KnockBack_8013EB8C(z);

    switch (z->state) {
    case 2:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type4F_Explode_8013E994(z);
        }
        break;
    case 1:
        if (ZakoAI_Type4F_KillUnlessMountState1_8013EBE8(z, thrower) == 0) {
            if (z->countdown != 0) {
                ZakoAI_Type4F_PlaceAtThrower_8013E934(z, thrower);
                count = z->countdown - 1;
                z->countdown = count;

                if (count == 0x1B) {
                    z->size = 0xA;
                }

                if (z->countdown == 0) {
                    ang = thrower->heading;
                    rem = (ang + 0x14A) % 0x1000;
                    z->velX = (s16)((u32)(rcos(rem) * 5) >> 9);
                    z->velZ = (s16)((u32)(rsin(rem) * 5) >> 9);
                    z->velY = -0x38;
                }
            } else {
                ZakoAI_Type4F_Bounce_8013E82C(z);
            }
        }
        break;
    }
}
