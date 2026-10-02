#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Range;

typedef struct {
    u8 pad0[0x298];
    u16 floorIgnoreObj;                 // Game.floorIgnoreObj (0x8298 = gameHi + 0x298)
} Unk800F4410;

extern ZakoCtl D_800E7890_zakoCtl;
extern Unk800F4410 D_800F4410_gameHi;
extern Zako D_800E6A20_zako[];
extern ZakoGen D_800E7860_zakoGen;
extern void (*D_800AF654_zakoGenHandlers[])(void);
extern void (*D_800AF430_zakoHandlers[])(Zako *);

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void Zako_UpdateSpikeContact_80052BE8(Zako *);
extern s16 Zako_UpdateKnockback_80052A44(Zako *);
extern void Zako_EndKnockback_80052900(Zako *);
extern void func_8013F660(Zako *);
extern void Zako_Defeat_80051F3C(Zako *);
extern void Zako_RunFrameHooks_8005762C(void);
extern void Zako_DebugDrawAreas_80058974(void);

// Updates every active enemy in D_800E6A20_zako (count in D_800E7890_zakoCtl):
// animation frame, turning, then its AI (Zako_UpdateSpikeContact_80052BE8 / Zako_UpdateKnockback_80052A44).
void Zako_UpdateAll_800511C4(void) {
    Zako *p;
    s32 i;
    s32 t;

    i = 0;
    D_800AF654_zakoGenHandlers[D_800E7860_zakoGen.mode]();
    for (; i < D_800E7890_zakoCtl.count; i++) {
        p = &D_800E6A20_zako[i];
        if (!((p->flags.w >> 4) & 1)) {
            continue;
        }
        if (p->roomObj != 0xFFFF) {
            D_800F4410_gameHi.floorIgnoreObj = p->roomObj;
        }
        p->flags.w &= ~0x100;
        p->animFrame++;
        if (((Range *)p->animTable)[p->anim].end < p->animFrame) {
            p->animFrame = ((Range *)p->animTable)[p->anim].start;
        }
        if (p->turnLeft != 0) {
            p->turnLeft--;
            t = p->turnStep + 0x1000;
            p->heading = (p->heading + t) % 0x1000;
            p->dir.vx = func_8002FC40(p->heading);
            p->dir.vz = func_8002FB70(p->heading);
        }
        Zako_UpdateSpikeContact_80052BE8(p);
        if (Zako_UpdateKnockback_80052A44(p) == 2) {
            Zako_EndKnockback_80052900(p);
            continue;
        }
        if (!((p->flags.w >> 18) & 1) && p->homeY + 0x800 < p->posY) {
            if (p->type == 0x3F) {
                func_8013F660(p);
            } else {
                Zako_Defeat_80051F3C(p);
            }
            continue;
        }
        if (p->kbMode == 0 || ((p->flags.w >> 21) & 1)) {
            D_800AF430_zakoHandlers[p->type](p);
        }
    }
    Zako_RunFrameHooks_8005762C();
    Zako_DebugDrawAreas_80058974();
}
