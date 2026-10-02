
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef struct 
{
  long vx;
  long vy;
  long vz;
  long pad;
} VECTOR;
typedef struct 
{
  short vx;
  short vy;
  short vz;
  short pad;
} SVECTOR;
typedef struct 
{
  unsigned char r;
  unsigned char g;
  unsigned char b;
  unsigned char cd;
} CVECTOR;
typedef struct 
{
  short vx;
  short vy;
} DVECTOR;
typedef struct 
{
  short m[3][3];
  long t[3];
} MATRIX;
#include "specterboss2.h"
typedef struct 
{
  u8 pad0[0x2C];
  u32 contact;                          // CollisionShape.contact: hitter type in bits 28-31 (6 ends the beam)
} HitShape;
extern Boss2Beam D_801452E0_beams[];
extern Boss2Ctl D_80144BE8_bossCtl;
extern u16 D_800AE9D0_rand1;
extern u8 D_80143F6C_beamRings[][0x54];
extern u8 D_80143F00_fxScripts[];
extern Boss2Part D_80144460_bossParts[];
extern u8 D_8014435C_beamTextures[][8];
extern void Effect_DrawTexturedSphere_8006E614(void *, s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern int Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(void *, void *, s32, s16);
extern void SpecterLand_Boss2_DropItem_8013DA54(SVECTOR *);
extern void SpecterLand_Boss2_BreakFloorAt_80142528(SVECTOR *);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
void SpecterLand_Boss2_UpdateBeams_8013E8D4(void)
{
  SVECTOR pts[16];
  SVECTOR *pt;
  Boss2Beam *s;
  s32 i;
  s32 k;
  u8 c;
  for (i = 3, s = D_801452E0_beams; i >= 0; i--, s++)
  {
    if (s->state == 0)
    {
      continue;
    }
    switch (s->state)
    {
      case 1:
        s->tail = *s->muzzle;
        s->pos = s->tail;
        s->width = 0x50;
        c = 0x40 - s->timer;
        Effect_DrawTexturedSphere_8006E614(&s->tail, s->timer * 24, s->kind + 3, ((c << 16) | (c << 8)) | c);
        s->timer = (s->timer * 3) / 4;
        if (s->timer != 0)
      {
        break;
      }
        s->vel.vx = s->tail.vx - s->from->vx;
        s->vel.vy = s->tail.vy - s->from->vy;
        s->vel.vz = s->tail.vz - s->from->vz;
        func_80030200(&s->vel, &s->vel);
        s->vel.vx = s->vel.vx / 24;
        s->vel.vy = s->vel.vy / 24;
        s->vel.vz = s->vel.vz / 24;
        s->state = 2;
        s->flight = 0;
        s->width = 0x16;
        if (s->kind == 0)
      {
        D_80144BE8_bossCtl.shake = (D_80144BE8_bossCtl.shakeVel = -0x20);
        D_80144BE8_bossCtl.shakeAxis = 0;
      }
        Effect_Spawn_80069918(0x114 - s->kind, &s->tail);
        Effect_SpawnRings_800702E4(&s->tail, D_80143F6C_beamRings[s->kind], 1, 0, &s->vel);
        Camera_Shake_80048A20(0);
        if (s->kind == 0)
      {
        D_80144BE8_bossCtl.flashKind = 0;
        D_80144BE8_bossCtl.flashTimer = (((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 8) & 7) + 9;
        Sound_PlaySE_800878D0(0x8F);
        Sound_PlaySE_800878D0(0x77);
        Sound_PlaySE_800878D0(0x93);
      }
      else
      {
        Sound_PlaySE_800878D0(0xA0);
      }
        break;

      case 2:
        s->flight++;
        if (s->kind == 0)
      {
        if (D_80144BE8_bossCtl.phase == 1)
        {
          if (s->width < 0x5C)
          {
            s->width += 8;
          }
          Effect_Spawn_80069918(0x2F, &s->pos);
          Effect_DrawTexturedSphere_8006E614(&s->pos, (((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 8) & 0x7F) + 0x50, 3, 0x606060);
        }
        else
          if (s->width < 0x2C)
        {
          s->width += 4;
        }
      }
      else
        if (s->width < 0x22)
      {
        s->width += 3;
      }
        s->pos.vx += s->vel.vx;
        s->pos.vy += s->vel.vy;
        s->pos.vz += s->vel.vz;
        Effect_SpawnFrom_8006974C(s->kind + 0xC8, &s->pos, D_80143F00_fxScripts, 0);
        if (((s->pos.vy >= (-0x3000)) || (s->flight >= 0x20)) || ((s->shape != 0) && ((((HitShape *)s->shape)->contact >> 28) == 6)))
      {
        if ((((s->pos.vy - (-0x3020)) < 0) ? (-(s->pos.vy - (-0x3020))) : (s->pos.vy - (-0x3020))) < 0x100)
        {
          s->pos.vy = -0x3020;
        }
        s->state = 3;
        s->timer = s->flight;
        Effect_Spawn_80069918(0x114 - s->kind, &s->pos);
        Effect_SpawnRings_800702E4(&s->pos, D_80143F6C_beamRings[s->kind], 1, 0, 0);
        if (s->kind == 1)
        {
          if ((((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 8) & 3) < 3)
          {
            D_80144BE8_bossCtl.itemDropped = 1;
            SpecterLand_Boss2_DropItem_8013DA54(&s->pos);
          }
          if (((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 8) & 1)
          {
            D_80144BE8_bossCtl.itemDropped = 1;
            SpecterLand_Boss2_DropItem_8013DA54(&s->pos);
          }
        }
        if ((D_80144BE8_bossCtl.phase == 1) && (s->kind == 0))
        {
          SpecterLand_Boss2_BreakFloorAt_80142528(&s->pos);
        }
      }
      else
      {
        SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(s, D_80144460_bossParts, 0x50, 0x200);
      }
        break;

      case 3:
        s->tail.vx += s->vel.vx;
        s->tail.vy += s->vel.vy;
        s->tail.vz += s->vel.vz;
        s->width -= 10;
        if (s->width < 8)
      {
        s->width = 8;
      }
        if ((--s->timer) == 0)
      {
        s->state = 0;
      }
        break;

    }

  }

  for (i = 3, s = D_801452E0_beams; i >= 0; i--, s++)
  {
    if (s->state != 0)
    {
      pt = pts;
      *pt = s->tail;
      for (k = 16; k > 0; pt++, k--)
      {
        pt->vx = ((s->tail.vx * k) + (s->pos.vx * (16 - k))) / 16;
        pt->vy = ((s->tail.vy * k) + (s->pos.vy * (16 - k))) / 16;
        pt->vz = ((s->tail.vz * k) + (s->pos.vz * (16 - k))) / 16;
      }

      Effect_DrawStrip_8006F430(pts, 16, D_8014435C_beamTextures[s->kind], s->width);
    }
  }

}
