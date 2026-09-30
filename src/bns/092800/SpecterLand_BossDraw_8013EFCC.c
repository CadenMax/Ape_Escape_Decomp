#include "ctx.h"
#include "game.h"
typedef struct { u8 pad0[0x2C]; s32 z; u8 pad30[0x86-0x30]; u8 mode; u8 pad87[9]; s8 velocity; u8 acceleration; } Obj;
extern Game D_800EC410_game;
extern s32 D_80141870_glowPhase;
extern u8 D_80141860_bossScale[];
extern void SpecterLand_DrawModel_8013D63C(Obj *,void *,s32);
void SpecterLand_BossDraw_8013EFCC(Obj *a) {
 s32 light;
 s32 phase;
 if(a->velocity) {
  a->z -= a->velocity;
  a->velocity += a->acceleration;
  a->acceleration += 8;
  if(a->velocity > 0) a->velocity=0;
 }
 light=0;
 if(a->mode==0) { phase=(D_800EC410_game.frame&1)*240; light=phase|0x10000; }
 else if(a->mode==2) { phase=D_80141870_glowPhase&15; if(phase>=8) phase=15-phase; light=(phase<<4)|0x10000; }
 else if(a->mode<2) { phase=D_80141870_glowPhase&7; if(phase>=4) phase=7-phase; light=(phase<<5)|0x10000; }
 SpecterLand_DrawModel_8013D63C(a,D_80141860_bossScale,light);
 D_80141870_glowPhase=(D_80141870_glowPhase+1)&255;
}
