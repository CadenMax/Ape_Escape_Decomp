#include "ctx.h"
#include "game.h"
typedef struct {u8 tag[3],len;u8 r,g,b,code;s16 x,y;u8 u,v;u16 clut,w,h;} Sprite;
typedef struct {u32 ot[4096];u8 pad[0x78];} DrawBuf;
typedef struct {u16 clutX,clutY,w,h;u8 u,pad9,v,padB;} Texture;
extern Game D_800EC410_game;
extern Texture D_8013B14C_iconTextures[];
s32 CardMenu_DrawIcon_80139484(s32 texture,s32 x,s32 y) {
 DrawBuf *buf;
 u32 *ot;
 ((Sprite *)D_800EC410_game.prim)->len=4;
 ((Sprite *)D_800EC410_game.prim)->code=0x65;
 ((Sprite *)D_800EC410_game.prim)->x=x;
 ((Sprite *)D_800EC410_game.prim)->y=y;
 ((Sprite *)D_800EC410_game.prim)->clut=(D_8013B14C_iconTextures[texture].clutY<<6)|((D_8013B14C_iconTextures[texture].clutX>>4)&63);
 ((Sprite *)D_800EC410_game.prim)->w=D_8013B14C_iconTextures[texture].w;
 ((Sprite *)D_800EC410_game.prim)->h=D_8013B14C_iconTextures[texture].h;
 ((Sprite *)D_800EC410_game.prim)->u=D_8013B14C_iconTextures[texture].u;
 ((Sprite *)D_800EC410_game.prim)->v=D_8013B14C_iconTextures[texture].v;
 buf=(DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
 ot=buf->ot;
 addPrim24(ot,D_800EC410_game.prim);
 D_800EC410_game.prim = (Sprite *)D_800EC410_game.prim + 1;
 return 0;
}
