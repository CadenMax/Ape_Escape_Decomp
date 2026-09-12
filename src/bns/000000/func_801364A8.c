#include "ctx.h"
typedef struct Pos {u8 m,s,f,pad[5];} Pos;
typedef struct Params {u8 a,b;u16 c;} Params;
typedef struct Input {char pad[0x158];u16 low;char pad15A[2];u32 high;} Input;
extern Input D_800E53E0;
extern s32 func_80025D84(Pos*),func_800240AC(s32,void*,void*),func_80024044(s32,void*),func_80024064(s32,void*),func_8002431C(s32,void*,void*);
extern void func_80013254(s32);
void func_801364A8(Pos *start,Pos *end,s32 mode,s32 restart){
 u8 result[8];Pos pos;Params params={1,mode,0};u32 limit,i;
 
 func_80025D84(start);limit=func_80025D84(end);
 do{
 if(restart){
 i=0;do{ s32 status;
 func_800240AC(13,&params,0);func_800240AC(21,start,0);func_800240AC(27,0,0);
 status=func_80024044(0,0);i++;if(status==2)break;
 }while(i<100);
 func_80024064(0,0);restart=0;
 }
 func_800240AC(16,0,result);
 pos.m=result[0];pos.s=result[1];pos.f=result[2];
 if((u32)func_80025D84(&pos)>limit)restart=1;
 func_80013254(0);
 }while(!(D_800E53E0.low|(D_800E53E0.high<<16)));
 func_8002431C(9,0,0);
}
