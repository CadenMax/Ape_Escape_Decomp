#include "ctx.h"
#include "pad.h"
typedef struct Pos {u8 m,s,f,pad[5];} Pos;
typedef struct Params {u8 a,b;u16 c;} Params;
extern Pad D_800E53E0_pad;
extern s32 CdPosToInt(Pos*),CdControl(s32,void*,void*),CdSync(s32,void*),CdReady(s32,void*),CdControlB(s32,void*,void*);
extern void Pad_Update_80013254(s32);
void Cutscene_PlayXAUntilButton_801364A8(Pos *start,Pos *end,s32 channel,s32 restart){
 u8 result[8];Pos pos;Params params={1,channel,0};u32 limit,i;
 
 CdPosToInt(start);limit=CdPosToInt(end);

 do{
 if(restart){
 i=0;do{ s32 status;
 CdControl(13,&params,0);CdControl(21,start,0);CdControl(27,0,0);
 status=CdSync(0,0);i++;if(status==2)break;
 }while(i<100);

 CdReady(0,0);restart=0;
 }

 CdControl(16,0,result);
 pos.m=result[0];pos.s=result[1];pos.f=result[2];

 if((u32)CdPosToInt(&pos)>limit)restart=1;
 Pad_Update_80013254(0);
 }while(!((u16)D_800E53E0_pad.held|(D_800E53E0_pad.held2<<16)));

 CdControlB(9,0,0);
}
