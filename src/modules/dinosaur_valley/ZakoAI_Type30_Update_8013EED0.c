#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type30_CopyMountPose_8013EE80(Zako *, Zako *);
extern void ZakoAI_Type30_DrawLampGlow_8013EE34(Zako *);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Zako_SpawnType_80056BE4(s32, s32, s32);
extern void ZakoAI_Type4F_PlaceAtThrower_8013E934(s32, Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

// The rider: copies its mount's (type 0x01, zako[parent]) pose and plays the mount's anim + 4; when it sees Spike
// (tested on the mount's animFrame 0) it spawns a type 0x4F bomb at its hand (SE 0x53); it is killed (not knocked off)
// when the mount's life reaches 0. The help text (PAL .bin 0x2C24F4) puts a monkey on the Triceratops's back; this
// rider is a zako, not that catchable monkey: in room 0x05 the Monkey slot does not move with the Triceratops
// (seen in PCSX-Redux, in-game tests round 14). Room 0x05's letter (message 77) and .ZED (types 0x01, 0x30 and
// three 0x4F) are unverified.
void ZakoAI_Type30_Update_8013EED0(Zako *e) {
    Zako *other;

    other = &D_800E6A20_zako[e->parent];

    if (!(((u32) e->flags.w >> 3) & 1)) {
        e->shadowSize = 0x32;
        e->turnSpeed = 0x5B;
        ZakoAI_Type30_CopyMountPose_8013EE80(e, other);
        e->flags.w |= 0x2000;
        e->attach0 = Zako_AllocAttachPoint_80057160(e, 0x12, -1);
        e->attach1 = Zako_AllocAttachPoint_80057160(e, 6, 0x45);
        e->state = 1;
        e->anim = 4;
        e->animFrame = ((AnimEntry *)e->animTable)[4].start;
        e->flags.w |= 8;
    }

    ZakoAI_Type30_CopyMountPose_8013EE80(e, other);
    ZakoAI_Type30_DrawLampGlow_8013EE34(e);

    if (other->life == 0) {
        Zako_Kill_80051EB8(e, 0);
    }

    switch (e->state) {
    case 1:
        if (e->anim != other->anim + 4) {
            e->anim = other->anim + 4;
            e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start;
        }

        if (other->animFrame == 0) {
            if (Zako_SeesPlayer_800567D8(e, 0x5A, 0xB50, 0x600) != 0) {
                ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako_SpawnType_80056BE4(0x4F, 0, e->slot), e);
                e->state = 2;
                e->anim = 9;
                e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start;
                Obj_PlaySE_80055424(e, 0x53);
            }
        }
        break;
    case 2:
        if (other->state != 1) {
            e->state = 1;
        } else if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            e->state = other->state;
        } else {
            break;
        }

        e->anim = other->anim + 4;
        e->animFrame = other->animFrame + ((AnimEntry *)e->animTable)[4].start;
        break;
    }
}
