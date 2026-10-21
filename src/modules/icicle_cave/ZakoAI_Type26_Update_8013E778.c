#include "ctx.h"
#include "zako.h"
typedef struct Anim {
    u16 start,end;
} Anim;
extern void ZakoAI_Type26_Init_8013E698(Zako*),ZakoAI_Type26_BurrowEffect_8013E528(Zako*),ZakoAI_Type26_CheckHit_8013E554(Zako*),ZakoAI_Type26_UpdateShots_8013E360(Zako*),ZakoAI_Type26_Emerge_8013E5E4(Zako*),ZakoAI_Type26_Fire_8013E674(Zako*);
extern void Zako_EmptyStub_80058154(Zako*,s32),Zako_FleePlayer_80055C9C(Zako*,s32),Zako_WalkSnap_80055480(Zako*),Zako_EnableCollision_80051DEC(Zako*),Obj_PlaySE_80055424(Zako*,s32),Zako_TurnToPlayer_8005698C(Zako*),Zako_DisableCollision_80051E54(Zako*),Zako_SetRandomDir_80055D48(Zako*,s32,s32);
extern s32 Obj_Countdown_800558AC(Zako*,s32),Zako_SeesPlayer_800567D8(Zako*,s32,s32,s32),Zako_IsSpikeInBoxXZ_80057084(Zako*,s32);
// Moves away from Spike with collision off and no shadow; Emerge then turns collision on and the shadow grows. It looks for
// him and fires shots (8 slots in D_801421D0_type26Shots, model 0x83), then shrinks the shadow, turns collision off and
// repeats. BurrowEffect plays at Emerge, at the end of state 6, and when state 6 starts from states 4 and 8, from state 5's
// anim-end test or from flag bit 20; state 2's anim-end time-out and state 5's first test start state 6 without it.
void ZakoAI_Type26_Update_8013E778(Zako *a) {
    if(!((a->flags.w>>3)&1)) {
        ZakoAI_Type26_Init_8013E698(a);
        a->flags.w|=8;
    }

    Zako_EmptyStub_80058154(a,a->radius);

    if((a->flags.w>>20)&1) {
        a->flags.w&=~0x100000;
        a->state=6;
        a->anim=0;
        a->animFrame=((Anim *)a->animTable)[0].start;
        ZakoAI_Type26_BurrowEffect_8013E528(a);
    }

    switch(a->state) {
    case 1:
        a->animFrame=((Anim *)a->animTable)[a->anim].start;
        Zako_FleePlayer_80055C9C(a,60);
        Zako_WalkSnap_80055480(a);

        if(!Obj_Countdown_800558AC(a,-1)) {
            ZakoAI_Type26_Emerge_8013E5E4(a);
            Zako_EnableCollision_80051DEC(a);
        }
        break;
    case 3:
        a->shadowSize+=5;

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=2;
            a->anim=2;
            a->animFrame=((Anim *)a->animTable)[2].start;
        }
        break;
    case 2:
        if(Zako_SeesPlayer_800567D8(a,360,-0x1000,0x800)) {
            a->state=7;
            a->anim=4;
            a->animFrame=((Anim *)a->animTable)[4].start;
            Obj_PlaySE_80055424(a,0x61);
        }
        else {
            if(Zako_SeesPlayer_800567D8(a,180,0,0x300)) {
                a->state=8;
                a->anim=4;
                a->animFrame=((Anim *)a->animTable)[4].start;
            }

            if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
                a->state=6;
                a->anim=0;
                a->animFrame=((Anim *)a->animTable)[0].start;
            }
        }
        break;
    case 8:
        Zako_TurnToPlayer_8005698C(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            ZakoAI_Type26_BurrowEffect_8013E528(a);
        }
        break;
    case 7:
        Zako_TurnToPlayer_8005698C(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=4;
            a->anim=3;
            a->animFrame=((Anim *)a->animTable)[3].start;
        }
        break;
    case 4:
        Zako_TurnToPlayer_8005698C(a);

        if((a->contact>>28)==6 || !Zako_SeesPlayer_800567D8(a,180,0,0x800) || Zako_SeesPlayer_800567D8(a,180,0,0x300)) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            ZakoAI_Type26_BurrowEffect_8013E528(a);
        }
        else if(a->animFrame==((Anim *)a->animTable)[a->anim].start+20) ZakoAI_Type26_Fire_8013E674(a);
        break;
    case 5:
        if(Zako_SeesPlayer_800567D8(a,180,0,0x300) || !Zako_SeesPlayer_800567D8(a,180,0,0x800) || !Zako_IsSpikeInBoxXZ_80057084(a,0x600)) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
        }

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            if(Zako_SeesPlayer_800567D8(a,180,0,0x800)) {
                a->state=4;
                a->anim=3;
                a->animFrame=((Anim *)a->animTable)[3].start;
                Zako_TurnToPlayer_8005698C(a);
            }
            else {
                a->state=6;
                a->anim=0;
                a->animFrame=((Anim *)a->animTable)[0].start;
                ZakoAI_Type26_BurrowEffect_8013E528(a);
            }
        }
        break;
    case 6:
        if(a->shadowSize) a->shadowSize-=5;
        Zako_DisableCollision_80051E54(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->shadowSize=0;
            Obj_Countdown_800558AC(a,45);
            a->state=1;
            a->anim=1;
            a->animFrame=((Anim *)a->animTable)[1].start;
            Zako_SetRandomDir_80055D48(a,60,0);
            ZakoAI_Type26_BurrowEffect_8013E528(a);
        }
        break;
    }

    ZakoAI_Type26_CheckHit_8013E554(a);
    ZakoAI_Type26_UpdateShots_8013E360(a);
}
