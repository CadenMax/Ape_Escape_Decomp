#include "ctx.h"
#include "zako.h"
typedef struct Anim {
    u16 start,end;
} Anim;
extern s32 D_80143898,D_8014389C;
extern u16 D_800AE9D0;
extern void func_8013F1D0(Zako*),Zako_TurnToPlayer_8005698C(Zako*),Obj_PlaySE_80055424(Zako*,s32),func_8013F010(Zako*),Zako_LoadModel_80052058(Zako*,s32),Zako_ClampAnimFrame_800570F4(Zako*,s32),func_8013EB6C(Zako*),Zako_Kill_80051EB8(Zako*,s32),Gimmick_Signal_8005B8A0(s32,s32,s32),func_8013ECF8(Zako*),func_8013F138(Zako*);
extern s32 func_8013EE1C(Zako*),Obj_Countdown_800558AC(Zako*,s32),Player_WithinXZ_80057114(s32,s32,s32);
void func_8013F2CC(Zako *a) {
    if(!((a->flags.w>>3)&1)) {
        func_8013F1D0(a);
        a->flags.w|=8;
    }
    switch(a->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(a);
        if(!func_8013EE1C(a) && !Obj_Countdown_800558AC(a,-1) && Player_WithinXZ_80057114(a->homeX,a->homeZ,0x400)) a->state=2;
        break;
    case 2:
        if(!a->anim) {
            a->animFrame++;
            if((u32)a->animFrame<(u32)((Anim *)a->animTable)[a->anim].end) break;
            a->anim=1;
            a->animFrame=((Anim *)a->animTable)[1].start;
        }
        if(!func_8013EE1C(a)) {
            if(a->animFrame==((Anim *)a->animTable)[a->anim].start+16) Obj_PlaySE_80055424(a,0x1A);
            if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
                a->state=1;
                a->anim=0;
                a->animFrame=((Anim *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a,60);
            }
        }
        break;
    case 3:
        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=1;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
        }
        break;
    case 4:
        a->velY+=4;
        if(a->velY>0) {
            a->state=5;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            a->velY=0;
            a->size=0;
            a->scaleX=600;
        }
        else a->posY+=a->velY;
        break;
    case 5:
        if(D_80143898) a->state=6;
        else if(a->scaleX) a->scaleX--;
        else {
            D_8014389C--;
            a->state=7;
            a->anim=4;
            a->animFrame=((Anim *)a->animTable)[4].start;
            a->size=15;
            a->hitFlash=0;
            func_8013F010(a);
        }
        break;
    case 6:
        if(!D_80143898) {
            a->state=5;
            a->scaleX=(((D_800AE9D0=D_800AE9D0*5+1)>>8)*60)/255;
        }
        break;
    case 7:
        a->velY+=4;
        a->posY+=a->velY;
        if(a->posY>a->homeY) {
            a->posY=a->homeY;
            a->state=1;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            Obj_PlaySE_80055424(a,0xB7);
        }
        break;
    case 8:
        a->hitFlash=1;
        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            Zako_LoadModel_80052058(a,0xA6);
            a->state=9;
            Obj_PlaySE_80055424(a,0x3B);
            Obj_Countdown_800558AC(a,40);
            a->animFrame--;
        }
        break;
    case 9:
        Zako_ClampAnimFrame_800570F4(a,((Anim *)a->animTable)[a->anim].end);
        if(a->countdown>20) func_8013EB6C(a);
        if(!Obj_Countdown_800558AC(a,-1)) {
            a->state=10;
            a->velY=0;
        }
        break;
    case 10:
        Zako_ClampAnimFrame_800570F4(a,((Anim *)a->animTable)[a->anim].end);
        a->velY-=2;
        a->posY+=a->velY;
        if(a->posY<a->homeY-3120) {
            Zako_Kill_80051EB8(a,1);
            Gimmick_Signal_8005B8A0(12,2,0);
        }
        break;
    }
    func_8013ECF8(a);
    func_8013F138(a);
}
