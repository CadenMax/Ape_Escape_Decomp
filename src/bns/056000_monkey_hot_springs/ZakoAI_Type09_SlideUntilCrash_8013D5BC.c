#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_80141164_type09CrashChunks[];
extern u8 D_800B1DB0_ringTemplate3[];
extern s32 ZakoAI_Type09_SpinSlide_8013D3B4(Zako *);
extern void Zako_AddHitSphereAttack800_8005838C(Zako *, SVECTOR *, s32, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, int, int, s16 *);

void ZakoAI_Type09_SlideUntilCrash_8013D5BC(Zako *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    if (ZakoAI_Type09_SpinSlide_8013D3B4(e) == 0) {
        return;
    }
    e->radius = 1;
    pos.vx = e->posX;
    pos.vy = e->posY - e->viewRadius / 2;
    pos.vz = e->posZ;
    Zako_AddHitSphereAttack800_8005838C(e, &pos, 0x12C, 0x204);
    Zako_ShakeCamera_800553EC(e, 2);
    Pad_Vibrate_8001418C(1, 0xF0, 5);
    Sound_PlaySE_800878D0(0x80);
    Sound_PlaySE_800878D0(0x79);
    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 2;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80);
        p2.vz = pos.vz + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 2;
        Effect_Spawn_80069918(6, &p2);
    }
    Effect_SpawnRings_800702E4(&pos, D_800B1DB0_ringTemplate3, 1, 0, &e->dir.vx);
    Effect_SpawnChunks_80070310(&pos, D_80141164_type09CrashChunks);
    Effect_SpawnChunks_80070310(&pos, D_80141164_type09CrashChunks + 0xC);
    e->state = 8;
    e->anim = 8;
    e->animFrame = e->animTable[0x10];
    e->unkA8 = 0x118;
    e->flags.w &= ~0x10000;
    e->velZ = 0;
    e->velY = 0;
    e->velX = 0;
}
