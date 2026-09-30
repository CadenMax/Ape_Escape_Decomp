#include "ctx.h"
#include "game.h"
typedef struct {u8 tag[3],len;u8 r,g,b,code;s16 x,y;u8 u,v;u16 clut,w,h;} Sprite;
typedef struct {u32 ot[4096];u8 pad[0x78];} DrawBuf;
typedef struct {u16 clutX,clutY,w,h;u8 u,pad9,v,padB;} Texture;
extern Game D_800EC410;
extern Texture D_8013B14C[];
s32 MemCard_DrawIcon_80139484(s32 texture,s32 x,s32 y) {
 DrawBuf *buf;
 u32 *ot;
 ((Sprite *)D_800EC410.prim)->len=4;
 ((Sprite *)D_800EC410.prim)->code=0x65;
 ((Sprite *)D_800EC410.prim)->x=x;
 ((Sprite *)D_800EC410.prim)->y=y;
 ((Sprite *)D_800EC410.prim)->clut=(D_8013B14C[texture].clutY<<6)|((D_8013B14C[texture].clutX>>4)&63);
 ((Sprite *)D_800EC410.prim)->w=D_8013B14C[texture].w;
 ((Sprite *)D_800EC410.prim)->h=D_8013B14C[texture].h;
 ((Sprite *)D_800EC410.prim)->u=D_8013B14C[texture].u;
 ((Sprite *)D_800EC410.prim)->v=D_8013B14C[texture].v;
 buf=(DrawBuf *)D_800EC410.db[D_800EC410.bufIdx].ot;
 ot=buf->ot;
 addPrim24(ot,D_800EC410.prim);
 D_800EC410.prim = (Sprite *)D_800EC410.prim + 1;
 return 0;
}
