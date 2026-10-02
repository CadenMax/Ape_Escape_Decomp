
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef struct 
{
  long vx;
  long vy;
  long vz;
  long pad;
} VECTOR;
typedef struct 
{
  short vx;
  short vy;
  short vz;
  short pad;
} SVECTOR;
typedef struct 
{
  unsigned char r;
  unsigned char g;
  unsigned char b;
  unsigned char cd;
} CVECTOR;
typedef struct 
{
  short vx;
  short vy;
} DVECTOR;
typedef struct 
{
  short m[3][3];
  long t[3];
} MATRIX;
typedef struct 
{
  u32 tag;
  u32 code;
  u32 xy0;
  u32 uv0;
  u32 xy1;
  u32 uv1;
  u32 xy2;
  u16 uv2;
  u16 pad2;
  u32 xy3;
  u16 uv3;
  u16 pad3;
} PolyFT4;
typedef struct 
{
  u32 tag;
  u32 code;
  u32 xy0;
  u32 xy1;
} LineF2;
typedef struct 
{
  u32 tag;
  u32 code;
} Tpage;
typedef struct 
{
  u32 ot[4096];
  u8 pad[0x78];
} DrawBuf;
typedef struct 
{
  u32 flags;
  u8 *prim;
  u32 *ot;
  s32 index;
  u8 pad[0x70];
  DrawBuf buf[2];
} Gfx;
typedef struct 
{
  u8 pad0[0x24];
  s32 posX;                             // Player.posX
  s32 posY;                             // Player.posY
  s32 posZ;                             // Player.posZ
  u8 pad30[0x60 - 0x30];
  s16 dirX;                             // Player.dir.vx
  s16 pad62;
  s16 dirZ;                             // Player.dir.vz
} Cam;
typedef struct 
{
  u8 pad0[0xA2];
  s8 stickLeftX;                        // Pad.stick.b[2], left stick X
  u8 padA3[0x180 - 0xA3];
  u16 leftMag;                          // Pad.leftMag
} Pad;
typedef struct 
{
  u8 pad0[0x30];
  u8 stillFrames;                       // CameraActor.stillFrames
  u8 pad31[0x38 - 0x31];
  u16 dist;                             // CameraActor.dist read as its low u16; the left stick Y adds / subtracts it to scratchpad[1]
  u8 pad3A[0x40 - 0x3A];
  s32 yaw;                              // CameraActor.yaw
} Obj;
typedef struct 
{
  s16 unk0;
  s16 unk2;
} Scr;
typedef struct 
{
  struct 
  {
    u16 vx;
    s16 vy;
  } s;
  s32 z;
} Out;
extern u8 D_800E69D6_camSlingshotAim;
extern u16 D_800EC2FE_playerState;
extern Pad D_800E53E0_pad;
extern s8 D_800E5483_padStickLeftY;
extern Cam D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern Gfx D_800EC410_game;
extern u8 D_800B8D70_aimMarkerTimer; // marker size counter: & 0x1F triangle wave in player states 0x82-0x84 / 0x86 (mode 2, either view), else reset to 0x13
extern s32 EventCam_IsPlaying_8004D124(void);
extern s32 StageActor_RoomId_8005AB20(void);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_80031350(SVECTOR *, void *, s32 *, s32 *);
extern s16 Ground_GetHeight_80043420(s32, s32, s32);
typedef struct { u32 addr : 24; u32 len : 8; } Tag;
// Slingshot aim marker (callers run it only with the Slingshot held). In the target view (camSlingshotAim) it
// draws a textured sprite at the screen centre (0xC0, 0x80), pulsing in player states 0x82-0x84 / 0x86.
// Otherwise, only in those states, pad input turns o->unk40 and the left stick Y moves scratchpad[1], and the
// sprite is drawn at half size at a point ahead of Spike, with a short line at the ground below it. Probably the
// "blue cursor" of the help text ("the bullet will be aimed at the blue cursor", PAL .bin 0x297464).
void Slingshot_AimMarker_8004AF98(Obj *o)
{
  s16 *scr = (s16 *) 0x1F800000;
  SVECTOR v;
  Out out;
  s32 sx;
  s32 sy;
  s32 mode;
  s32 half;
  s16 x;
  s16 y;
  s32 i;
  s16 w;
  s16 h;
  s32 t;
  Pad *pad;
  LineF2 *l;
  Tpage *tp;
  PolyFT4 *p;
  u8 *pp;
  u32 *ot;
  mode = 1;
  half = 0;
  if (EventCam_IsPlaying_8004D124() != 0)
  {
    return;
  }
  if (D_800E69D6_camSlingshotAim != 0)
  {
    x = 0xC0;
    y = 0x80;
    switch (D_800EC2FE_playerState)
    {
      case 0x82:

      case 0x83:

      case 0x84:

      case 0x86:
        mode = 2;
        break;

    }

  }
  else
  {
    half = 1;
    switch (D_800EC2FE_playerState)
    {
      case 0x82:

      case 0x83:

      case 0x84:

      case 0x86:
        break;

      default:
        mode = 0;
        goto end;

    }

    {
      pad = &D_800E53E0_pad;
      mode = 2;
      if ((pad->leftMag >= 0x33) && (StageActor_RoomId_8005AB20() == 0))
      {
        if (pad->stickLeftX > 0)
        {
          o->yaw = (o->yaw + 0xFEA) % 0x1000;
        }
        else
        {
          o->yaw = (o->yaw + 0x1016) % 0x1000;
        }
        // do/while(0): scheduling barrier
        do {o->stillFrames = 0;}while(0);
        if (D_800E5483_padStickLeftY < (-0x50))
        {
          scr[1] += o->dist;
          {
            s32 nv = scr[1];
            if ((D_800EC2A0_player.posY - 0x40) < nv)
            {
              scr[1] = D_800EC2A0_player.posY - 0x40;
            }
          }
        }
        else
          if (D_800E5483_padStickLeftY > 0x50)
        {
          scr[1] -= o->dist;
        }
      }
      func_8002FB20(&D_800E7980_viewMatrix);
      func_8002FB50(&D_800E7980_viewMatrix);
      v.vy = D_800EC2A0_player.posY - 0x80;
      v.vx = D_800EC2A0_player.posX + (D_800EC2A0_player.dirX / 3);
      v.vz = D_800EC2A0_player.posZ + (D_800EC2A0_player.dirZ / 3);
      func_80031350(&v, &out.s, &out.z, &out.z);
      x=out.s.vx;y=out.s.vy;
      v.vy = Ground_GetHeight_80043420(v.vx, v.vy, v.vz);
      func_80031350(&v, &out.s, &out.z, &out.z);
      pp = D_800EC410_game.prim;
      {
      // block-local ot: a single-set pseudo, separate from the loop's ot below
      u32 *ot;
      s32 idx;
      u16 ux;
      // volatile: keeps the lhu + sign-extend pair instead of a single lh
      ux = *(volatile u16 *)&out.s.vx;
      sy = out.s.vy << 16;
      sx = (s16)ux;
      idx = D_800EC410_game.index;
      pp[3] = 3;
      ((LineF2 *) pp)->code = 0x43010101;
      ((LineF2 *) pp)->xy0 = sy | ((sx - 7) & 0xFFFF);
      ((LineF2 *) pp)->xy1 = sy | ((sx + 7) & 0xFFFF);
      ot = D_800EC410_game.buf[idx].ot;
      ((Tag *) pp)->addr = ((Tag *) ot)[2].addr;
      ((Tag *) ot)[2].addr = (u32) pp;
      pp += sizeof(LineF2);
      pp[3] = 1;
      ((Tpage *) pp)->code = 0xE1000200;
      ((Tag *) pp)->addr = ((Tag *) ot)[2].addr;
      ((Tag *) ot)[2].addr = (u32) pp;
      }
      pp += sizeof(Tpage);
      D_800EC410_game.prim = pp;
    }
  }
  end:
  if (mode == 0)
  {
    return;
  }

  for (i = 2; i > 0; i--)
  {
    if (mode == 2)
    {
      t = D_800B8D70_aimMarkerTimer & 0x1F;
      if (t >= 0x10)
      {
        t = 0x1F - t;
      }
      w = t + 0xC;
      h = t + 0xC;
    }
    else
    {
      D_800B8D70_aimMarkerTimer = 0x13;
      w = 0x18;
      h = w;
    }
    ot = D_800EC410_game.buf[D_800EC410_game.index].ot;
    p = (PolyFT4 *) D_800EC410_game.prim;
    if (half)
    {
      w = ((s16) w) >> 1;
      h = ((s16) h) >> 1;
    }
    ((u8 *) p)[3] = 9;
    p->code = 0x2F000000;
    p->xy0 = ((y - ((s16) h)) << 16) | ((x - ((s16) w)) & 0xFFFF);
    p->xy1 = ((y - ((s16) h)) << 16) | ((x + ((s16) w)) & 0xFFFF);
    p->xy2 = ((y + ((s16) h)) << 16) | ((x - ((s16) w)) & 0xFFFF);
    p->xy3 = ((y + ((s16) h)) << 16) | ((x + ((s16) w)) & 0xFFFF);
    p->uv0 = 0x7D2D0040;
    p->uv1 = 0x1B006F;
    p->uv2 = 0x3040;
    p->uv3 = 0x306F;
    ((Tag *) p)->addr = ((Tag *) &ot[1])->addr;
    ((Tag *) &ot[1])->addr = (u32) p;
    p++;
    D_800EC410_game.prim = (u8 *) p;
  }

  D_800B8D70_aimMarkerTimer++;
}
