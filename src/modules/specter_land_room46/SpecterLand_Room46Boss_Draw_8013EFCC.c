#include "ctx.h"
#include "game.h"
#include "room46boss.h"
extern Game D_800EC410_game;
extern s32 D_80141870_glowPhase;
extern u8 D_80141860_bossScale[];
extern void SpecterLand_DrawModel_8013D63C(Room46BossBody *,void *,s32);
void SpecterLand_Room46Boss_Draw_8013EFCC(Room46BossBody *a) {
 s32 light;
 s32 phase;

 if(a->recoil) {
  a->posZ -= a->recoil;
  a->recoil += a->recoilStep;
  a->recoilStep += 8;

  if(a->recoil > 0) a->recoil=0;
 }

 light=0;
 if(a->hp==0) { phase=(D_800EC410_game.frame&1)*240; light=phase|0x10000; }
 else if(a->hp==2) { phase=D_80141870_glowPhase&15; if(phase>=8) phase=15-phase; light=(phase<<4)|0x10000; }
 else if(a->hp<2) { phase=D_80141870_glowPhase&7; if(phase>=4) phase=7-phase; light=(phase<<5)|0x10000; }
 SpecterLand_DrawModel_8013D63C(a,D_80141860_bossScale,light);
 D_80141870_glowPhase=(D_80141870_glowPhase+1)&255;
}
