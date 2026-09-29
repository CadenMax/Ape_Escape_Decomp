#include "ctx.h"
typedef struct Anim {
    u16 start,end;
} Anim;
typedef struct Actor {
    char pad0[0x28];
    s32 y;
    char pad2C[0x5C - 0x2C];
    u16 frame;
    char pad5E[0x7F - 0x5E];
    u8 anim,state;
    char pad81[3];
    u8 active;
    char pad85[3];
    Anim *frames;
    char pad8C[10];
    s16 speed;
    char pad98[2];
    s16 homeX,homeY,homeZ;
    char padA0[0xC2 - 0xA0];
    s16 timer;
    char padC4[4];
    u8 count,damage;
    char padCA[0xE0 - 0xCA];
    u32 flags;
} Actor;
extern s32 D_80143898,D_8014389C;
extern u16 D_800AE9D0;
extern void func_8013F1D0(Actor*),func_8005698C(Actor*),Obj_PlaySE_80055424(Actor*,s32),func_8013F010(Actor*),func_80052058(Actor*,s32),func_800570F4(Actor*,s32),func_8013EB6C(Actor*),func_80051EB8(Actor*,s32),func_8005B8A0(s32,s32,s32),func_8013ECF8(Actor*),func_8013F138(Actor*);
extern s32 func_8013EE1C(Actor*),Obj_Countdown_800558AC(Actor*,s32),Player_WithinXZ_80057114(s32,s32,s32);
void func_8013F2CC(Actor *a) {
    if(!((a->flags>>3)&1)) {
        func_8013F1D0(a);
        a->flags|=8;
    }
    switch(a->state) {
    case 1:
        func_8005698C(a);
        if(!func_8013EE1C(a) && !Obj_Countdown_800558AC(a,-1) && Player_WithinXZ_80057114(a->homeX,a->homeZ,0x400)) a->state=2;
        break;
    case 2:
        if(!a->anim) {
            a->frame++;
            if((u32)a->frame<(u32)a->frames[a->anim].end) break;
            a->anim=1;
            a->frame=a->frames[1].start;
        }
        if(!func_8013EE1C(a)) {
            if(a->frame==a->frames[a->anim].start+16) Obj_PlaySE_80055424(a,0x1A);
            if((u32)a->frame>=(u32)a->frames[a->anim].end) {
                a->state=1;
                a->anim=0;
                a->frame=a->frames[0].start;
                Obj_Countdown_800558AC(a,60);
            }
        }
        break;
    case 3:
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            a->state=1;
            a->anim=0;
            a->frame=a->frames[0].start;
        }
        break;
    case 4:
        a->speed+=4;
        if(a->speed>0) {
            a->state=5;
            a->anim=0;
            a->frame=a->frames[0].start;
            a->speed=0;
            a->count=0;
            a->timer=600;
        }
        else a->y+=a->speed;
        break;
    case 5:
        if(D_80143898) a->state=6;
        else if(a->timer) a->timer--;
        else {
            D_8014389C--;
            a->state=7;
            a->anim=4;
            a->frame=a->frames[4].start;
            a->count=15;
            a->active=0;
            func_8013F010(a);
        }
        break;
    case 6:
        if(!D_80143898) {
            a->state=5;
            a->timer=(((D_800AE9D0=D_800AE9D0*5+1)>>8)*60)/255;
        }
        break;
    case 7:
        a->speed+=4;
        a->y+=a->speed;
        if(a->y>a->homeY) {
            a->y=a->homeY;
            a->state=1;
            a->anim=0;
            a->frame=a->frames[0].start;
            Obj_PlaySE_80055424(a,0xB7);
        }
        break;
    case 8:
        a->active=1;
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            func_80052058(a,0xA6);
            a->state=9;
            Obj_PlaySE_80055424(a,0x3B);
            Obj_Countdown_800558AC(a,40);
            a->frame--;
        }
        break;
    case 9:
        func_800570F4(a,a->frames[a->anim].end);
        if(a->damage>20) func_8013EB6C(a);
        if(!Obj_Countdown_800558AC(a,-1)) {
            a->state=10;
            a->speed=0;
        }
        break;
    case 10:
        func_800570F4(a,a->frames[a->anim].end);
        a->speed-=2;
        a->y+=a->speed;
        if(a->y<a->homeY-3120) {
            func_80051EB8(a,1);
            func_8005B8A0(12,2,0);
        }
        break;
    }
    func_8013ECF8(a);
    func_8013F138(a);
}
