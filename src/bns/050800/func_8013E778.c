#include "ctx.h"
typedef struct Anim {
    u16 start,end;
} Anim;
typedef struct Actor {
    char pad0[0x44];
    s16 size;
    char pad46[10];
    u32 hit;
    char pad54[8];
    u16 frame;
    char pad5E[0x7F - 0x5E];
    u8 anim,state;
    char pad81[7];
    Anim *frames;
    char pad8C[0xA0 - 0x8C];
    s16 distance;
    char padA2[0xE0 - 0xA2];
    u32 flags;
} Actor;
extern void func_8013E698(Actor*),func_8013E528(Actor*),func_8013E554(Actor*),func_8013E360(Actor*),func_8013E5E4(Actor*),func_8013E674(Actor*);
extern void func_80058154(Actor*,s32),func_80055C9C(Actor*,s32),func_80055480(Actor*),func_80051DEC(Actor*),Obj_PlaySE_80055424(Actor*,s32),func_8005698C(Actor*),func_80051E54(Actor*),func_80055D48(Actor*,s32,s32);
extern s32 Obj_Countdown_800558AC(Actor*,s32),func_800567D8(Actor*,s32,s32,s32),func_80057084(Actor*,s32);
void func_8013E778(Actor *a) {
    if(!((a->flags>>3)&1)) {
        func_8013E698(a);
        a->flags|=8;
    }
    func_80058154(a,a->size);
    if((a->flags>>20)&1) {
        a->flags&=~0x100000;
        a->state=6;
        a->anim=0;
        a->frame=a->frames[0].start;
        func_8013E528(a);
    }
    switch(a->state) {
    case 1:
        a->frame=a->frames[a->anim].start;
        func_80055C9C(a,60);
        func_80055480(a);
        if(!Obj_Countdown_800558AC(a,-1)) {
            func_8013E5E4(a);
            func_80051DEC(a);
        }
        break;
    case 3:
        a->distance+=5;
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            a->state=2;
            a->anim=2;
            a->frame=a->frames[2].start;
        }
        break;
    case 2:
        if(func_800567D8(a,360,-0x1000,0x800)) {
            a->state=7;
            a->anim=4;
            a->frame=a->frames[4].start;
            Obj_PlaySE_80055424(a,0x61);
        }
        else {
            if(func_800567D8(a,180,0,0x300)) {
                a->state=8;
                a->anim=4;
                a->frame=a->frames[4].start;
            }
            if((u32)a->frame>=(u32)a->frames[a->anim].end) {
                a->state=6;
                a->anim=0;
                a->frame=a->frames[0].start;
            }
        }
        break;
    case 8:
        func_8005698C(a);
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            a->state=6;
            a->anim=0;
            a->frame=a->frames[0].start;
            func_8013E528(a);
        }
        break;
    case 7:
        func_8005698C(a);
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            a->state=4;
            a->anim=3;
            a->frame=a->frames[3].start;
        }
        break;
    case 4:
        func_8005698C(a);
        if((a->hit>>28)==6 || !func_800567D8(a,180,0,0x800) || func_800567D8(a,180,0,0x300)) {
            a->state=6;
            a->anim=0;
            a->frame=a->frames[0].start;
            func_8013E528(a);
        }
        else if(a->frame==a->frames[a->anim].start+20) func_8013E674(a);
        break;
    case 5:
        if(func_800567D8(a,180,0,0x300) || !func_800567D8(a,180,0,0x800) || !func_80057084(a,0x600)) {
            a->state=6;
            a->anim=0;
            a->frame=a->frames[0].start;
        }
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            if(func_800567D8(a,180,0,0x800)) {
                a->state=4;
                a->anim=3;
                a->frame=a->frames[3].start;
                func_8005698C(a);
            }
            else {
                a->state=6;
                a->anim=0;
                a->frame=a->frames[0].start;
                func_8013E528(a);
            }
        }
        break;
    case 6:
        if(a->distance) a->distance-=5;
        func_80051E54(a);
        if((u32)a->frame>=(u32)a->frames[a->anim].end) {
            a->distance=0;
            Obj_Countdown_800558AC(a,45);
            a->state=1;
            a->anim=1;
            a->frame=a->frames[1].start;
            func_80055D48(a,60,0);
            func_8013E528(a);
        }
        break;
    }
    func_8013E554(a);
    func_8013E360(a);
}
