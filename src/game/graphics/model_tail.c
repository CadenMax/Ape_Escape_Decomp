// model_tail.c: drawing models, the tail of their original file (model.c): the F3 / F4 / FT3 / GT3 / FT4 /
// GT4 emitters, the screen-space drawers (textured, wireframe, env-mapped, rainbow) and the quad
// subdivision of near textured quads, 0x80018EC0-0x8001F3BC, Model_EmitF3 .. Model_SubdivFT4 in address
// order. The link layout shows one original file from Model_CopyNthFace at 0x80015F90 to here (nop padding
// on both sides: 2 words after Matrix_Copy, 1 before Ot_SkipEmptyRuns at 0x8001F3C0, no boundary in
// between); it is split in three only because no single setting of this build reproduces all of it:
// RoomModels_Draw and Model_EmitG4 need MASPSX, while the FT3/GT3/FT4/GT4 emitters need -mhard-float (the
// loop-invariant hoisting pin) with GNU as. This part builds with 2.8.1 -O2 -G0 -mhard-float and GNU as.
#include "ctx.h"
#include "tag24.h"
#include "game.h"

// GTE macros from include/gte_extra.h: gte_nclip_bm (nclip + "memory" clobber, so cse does not forward the
// sxy word stores into the lw after it); avsz2_cpu / avsz3_cpu / avsz4_cpu (CPU-side average of the vertex sz
// words: the `add`s can only come from asm); gte_ldsxy3_m (SXY0-2 loaded from three memory operands),
// gte_stsxy3_nmm (SXY0-2 stored with the load->store hazard nop in front), and gte_ldL11L12 / gte_ldL31L32,
// the light-matrix rows (ctc2 $8 / $11) that the subdivision midpoint code borrows for mvmva sums.

// local, gte_extra.h style
#define gte_ldsxy012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                             \
        "nop;"                                        \
        "mtc2   %1, $13;"                             \
        "nop;"                                        \
        "mtc2   %2, $14"                              \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#define gte_ldsz1_m( r0 ) __asm__ volatile ( "lwc2   $17, %0" : : "m"( *(r0) ) )
#define gte_ldsz2_m( r0 ) __asm__ volatile ( "lwc2   $18, %0" : : "m"( *(r0) ) )
#define gte_ldsz3_m( r0 ) __asm__ volatile ( "lwc2   $19, %0" : : "m"( *(r0) ) )
#define gte_ldrgb_m( r0 ) __asm__ volatile ( "lwc2   $6, %0" : : "m"( *(r0) ) )
#define gte_stotz_m( r0 ) __asm__ volatile ( "swc2   $7, %0" : "=m"( *(r0) ) )
#define gte_stsxy3_m( r0, r1, r2 ) __asm__ volatile (           \
        "swc2   $12, %0;"                                       \
        "swc2   $13, %1;"                                       \
        "swc2   $14, %2"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ),         \
          "=m"( *(long *)(r2) ) )
//  LINE_F4 / LINE_F5 point stores at fixed offsets from the prim pointer --
// local, in the style of inline_n.h's gte_stsxy3_f3
#define gte_stsxy3_lf4( r0 ) __asm__ volatile (                 \
        "swc2   $12, 8( %0 );"                                  \
        "swc2   $13, 12( %0 );"                                 \
        "swc2   $14, 16( %0 );"                                 \
        "swc2   $12, 20( %0 )"                                  \
        :                                                       \
        : "r"( r0 )                                             \
        : "memory" )
#define gte_stsxy3_lf5( r0 ) __asm__ volatile (                 \
        "swc2   $12, 8( %0 );"                                  \
        "swc2   $13, 12( %0 );"                                 \
        "swc2   $14, 20( %0 );"                                 \
        "swc2   $12, 24( %0 )"                                  \
        :                                                       \
        : "r"( r0 )                                             \
        : "memory" )

// A projected vertex (D_800E7DC0_projVerts): screen xy and depth.
typedef struct {
    u32 sxy;
    s32 sz;
} ProjVert;

// The scratchpad (0x1F800000) as Model_EmitF3_80018EC0 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[0x3CC - 0x3C4];
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[8];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} EmitF3Scratch;

// EmitF3Scratch's address, kept as a pointer or an integer.
typedef union { EmitF3Scratch *p; u32 i; } EmitF3ScratchPtr;

// The scratchpad (0x1F800000) as Model_EmitF4_800191F8 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u8 pad3C6[2];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 mode;
    u16 tpage;
} EmitF4Scratch;

// EmitF4Scratch's address, kept as a pointer or an integer.
typedef union { EmitF4Scratch *p; u32 i; } EmitF4ScratchPtr;

// The scratchpad (0x1F800000) as Model_EmitFT3_8001980C and Model_EmitGT3_80019DFC use it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u8 pad3C6[2];
    u8 ci[4];
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[4];
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 mode;
    u16 tpage;
} EmitTex3Scratch;

// EmitTex3Scratch's address, kept as a pointer or an integer.
typedef union { EmitTex3Scratch *p; u32 i; } EmitTex3ScratchPtr;

// A model header as Model_DrawFlags7_8001A434 reads it.
typedef struct {
    u8 pad[0xE];
    u16 count;
} Flags7Hdr;

// The scratchpad (0x1F800000) as Model_DrawFlags7_8001A434 sets it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Flags7Scratch;

// A model's words as Model_DrawFlags7_8001A434 reads them.
typedef struct {
    Flags7Hdr *hdr;
    CVECTOR *colors;
    u8 *prims;
} Flags7Model;

// A projected vertex as the FT4/GT4 emitters read it: its depth as a word or a halfword.
typedef struct {
    u32 sxy;
    union {
        s32 sz;
        struct { u16 z, pad; } h;
    } z;
} ProjVertZ;

// A texture coordinate pair.
typedef struct {
    u8 u, v;
} TexUV;

// A vertex of a quad being emitted: screen xy and depth.
typedef struct {
    union {
        u32 w;
        struct { s16 x, y; } d;
    } sxy;

    union {
        u32 w;
        struct { s16 z, pad; } f;
    } zz;
} QuadVert;

// An FT4 quad as Model_EmitFT4_8001A5B8 gathers it.
typedef struct QuadFT4 {
    QuadVert v[4];
    u32 rgb;
    u32 uvc0;
    u32 uvt1;
    u32 uv23;
    u8 code;
} QuadFT4;

// The scratchpad (0x1F800000) as Model_EmitFT4_8001A5B8 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u8 pad3C6[2];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 clip;
    u16 tpage;
} EmitFT4Scratch;

// EmitFT4Scratch's address, kept as a pointer or an integer.
typedef union { EmitFT4Scratch *p; u32 i; } EmitFT4ScratchPtr;

// A GT4 quad as Model_EmitGT4_8001B3EC gathers it.
typedef struct QuadGT4 {
    QuadVert v[4];
    u32 col[4];
    u32 uvc0;
    u32 uvt1;
    u32 uv23;
    u8 code;
} QuadGT4;

// The scratchpad (0x1F800000) as Model_EmitGT4_8001B3EC uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 clip;
    u16 tpage;
} EmitGT4Scratch;

// EmitGT4Scratch's address, kept as a pointer or an integer.
typedef union { EmitGT4Scratch *p; u32 i; } EmitGT4ScratchPtr;

// A projected vertex with a halfword depth.
typedef struct {
    u32 sxy;
    s16 sz;
    s16 pad;
} ProjVertS16;

// A model's words as the screen-space drawers read them: the prim list.
typedef struct {
    u8 pad0[8];
    u8 *prims;
} PrimListModel;

// The scratchpad as Model_DrawScreenTex_8001C308 and Model_DrawWireframe_8001C938 use it.
typedef struct {
    u8 pad0[0x3C4];
    u32 sxy[4];
    s32 otz;
    s32 opz;
    s16 idx[4];
} ScreenTexScratch;

// A POLY_FT3 packet.
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} PolyFT3;

// A POLY_FT4 packet.
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} PolyFT4;

// A LINE_F4 packet.
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
    u32 term;
} LineF4;

// A LINE_F5 packet.
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
    u32 xy4;
    u32 term;
} LineF5;

// A screen position.
typedef struct {
    s16 x, y;
} ScreenXY;

// A projected vertex as Model_DrawEnvMap_8001CE74 reads it.
typedef struct {
    ScreenXY sxy;
    s16 sz;
    s16 pad;
} ProjVertXY;

// The scratchpad as Model_DrawEnvMap_8001CE74 uses it.
typedef struct {
    u8 pad0[0x3CC];
    ScreenXY sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 pad3E8[4];
    s16 idx[4];
    u8 pad3F4[0];
    u8 flags;
} EnvMapScratch;

// An entry of D_800EA126_vertWorkUV: the env-map UV the UV functions wrote.
typedef struct {
    u16 uv;
    u16 pad[3];
} VertWorkUV;

// A POLY_FT4 packet written a word or halfword at a time.
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4Words;

// A projected vertex as Model_RainbowColours_8001D4C8 reads it.
typedef struct {
    s16 unk0;
    s16 sy;                             // projected screen y
    s16 unk4;
    s16 unk6;
} RainbowVert;

// The head of a prim record of a model's prim list.
typedef struct {
    u8 b0, len, b2, code;
    u32 w1;
    u32 w2;
} PrimHead;

// A model's words as Model_DrawRainbow_8001D550 reads them: the prim list.
typedef struct {
    u8 pad[8];
    PrimHead *p;
} RainbowModel;

// The scratchpad (0x1F800000) as Model_DrawRainbow_8001D550 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} RainbowScratch;

// RainbowScratch's address, kept as a pointer or an integer.
typedef union { RainbowScratch *p; u32 i; } RainbowScratchPtr;

// A texture coordinate pair, or the halfword it makes.
typedef union {
    struct { u8 u, v; } c;
    u16 h;
} TexUVHalf;

// A GT4 quad as Model_SubdivGT4_8001DB94 splits it.
typedef struct {
    QuadVert v[4];
    u32 col[4];
    union { struct { TexUVHalf uv; u16 clut; } f; u32 w; } t0;
    union { struct { TexUVHalf uv; u16 tpage; } f; u32 w; } t1;
    union { TexUVHalf uv; u16 h; } t2;
    union { TexUVHalf uv; u16 h; } t3;
    u8 code;
} SubdivQuadGT4;

// A POLY_GT4 packet.
typedef struct {
    u8 tag[3];
    u8 len;
    union { u32 w; struct { u8 r, g, b, code; } b; } rc0;
    u32 xy0;
    u32 uvc0;
    u32 rgb1;
    u32 xy1;
    u32 uvt1;
    u32 rgb2;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 rgb3;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyGT4;

// The scratchpad (0x1F800000) as Model_SubdivGT4_8001DB94 and Model_SubdivFT4_8001E848 use it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    u16 idx[4];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} SubdivScratch;

// SubdivScratch's address, kept as a pointer or an integer.
typedef union { SubdivScratch *p; u32 i; } SubdivScratchPtr;

// An FT4 quad as Model_SubdivFT4_8001E848 splits it.
typedef struct SubdivQuadFT4 {
    QuadVert v[4];
    union { CVECTOR rgb; u32 rgbw; } c;
    union { struct { TexUV uv0; u16 clut; } f; u32 uvc0; } t0;
    union { struct { TexUV uv1; u16 tpage; } f; u32 uvt1; } t1;
    union { TexUV uv2; u16 uv2h; } t2;
    union { TexUV uv3; u16 uv3h; } t3;
    u8 code;
} SubdivQuadFT4;

// A POLY_FT4 packet as Model_SubdivFT4_8001E848 writes it.
typedef struct {
    u8 tag[3];
    u8 len;
    union { u32 w; struct { u8 r, g, b, code; } b; } rc;
    u32 xy0;
    u32 uvc0_;
    u32 xy1;
    u32 uvt1_;
    u32 xy2;
    u16 uv2_;
    u16 pad2;
    u32 xy3;
    u16 uv3_;
    u16 pad3;
} PolyFT4Halves;

extern u8 *D_800EC414_gamePrim;
extern Game D_800EC410_game;
extern VertWorkUV D_800EA126_vertWorkUV[];
extern s32 D_800AE940_rainbowColours[];
extern u32 D_800EA120_vertWork[];

u8 *Model_EmitFT4_8001A5B8(u32 *ot, u8 *p, ProjVertZ *v);
u8 *Model_EmitGT4_8001B3EC(u32 *ot, u8 *p, ProjVertZ *v);
u8 *Model_SubdivGT4_8001DB94(u32 *ot, u8 *prim, SubdivQuadGT4 *p, s32 depth);
u8 *Model_SubdivFT4_8001E848(u32 *ot, u8 *prim, SubdivQuadFT4 *p, s32 depth);
extern u8 *Model_EmitG3_80018270(void *, u8 *, void *);
extern u8 *Model_EmitG4_80018624(void *, u8 *, void *);

static inline void addp(u32 *o, void *q) { u32 t = getaddr24(o); setaddr24m(o, (u32)q << 8); setaddr24m(q, t); }

// ---- Prim emitters -------------------------------------------------------

#define s (sp.p)

u8 *Model_EmitF3_80018EC0(u32 *ot, u8 *p, ProjVert *v) {
    EmitF3ScratchPtr sp = { (EmitF3Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1; s16 x2;
    s32 mn, mx;
    s32 t, t2;
    s32 i0, i1, i2;
    s32 my; s16 y2;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        a = v[a].sxy;
        b = v[b].sxy;
        c = w1 & 0xFFFF;
        *(u32 *)&s->idx[2] = w1;
        c = v[c].sxy;
        gte_ldsxy012(a, b, c);
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        *(u32 *)&s->sxy[2] = c;
        gte_nclip_b();
        x0 = s->sxy[0].vx;
        x1 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (x1 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (x1 < mn) mn = x1;
        } else {
            mx = mn;
            if (mx < x1) mx = x1;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) {
            p += 0x10;
            continue;
        }

        x0 = s->sxy[0].vy;
        x1 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (x1 < x0) {
            my = mn;
            if (my < x0) my = x0;

            if (x1 < mn) mn = x1;
        } else {
            my = mn;
            if (my < x1) my = x1;

            if (x0 < mn) mn = x0;
        }

        if (my < 0 || mn > 0x100) {
            p += 0x10;
            continue;
        }

        gte_stopz(&s->opz);
        t = mx; // dead: keeps mx/my canonical over mn in cse; needed for the byte match
        t = my;
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->opz < 0 || s->otz < 0x1B || (!(s->emitFlags & 1) && s->otz - s->fogStart > 0x100)) {
            p += 0x10;
            continue;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        b = (u32)ot;

        if (!(s->emitFlags & 1)) {
            b += s->otz << 2;
        }

        {
            u32 t;
            t = getaddr24(b);
            setaddr24m(b, (u32)prim << 8);
            setaddr24m(prim, t);
        }

        x0 = ((s->otz - s->fogStart) * s->fogScale) >> 12;
        s->otz = x0;
        gte_ldrgb_m(&s->cols[p[0xC]]);
        w1 = x0 >= 0;
        if (w1) {
            if (x0 < 0x1001) {
                t2 = x0;
            } else {
                t2 = 0x1000;
            }
        } else {
            t2 = 0;
        }

        s->otz = t2;
        gte_lddp(t2);
        gte_dpcs();

        if (p[3] & 2) {
            t = p[2];
            prim[3] = 5;
            *(u32 *)(prim + 4) = (t << 2) | 0xE1000200;
            prim += 4;
        } else {
            prim[3] = 4;
        }

        gte_strgb(prim + 4);
        gte_stsxy3_f3(prim);
        prim[7] = p[3];
        prim += 0x14;
        p += 0x10;
    } while ((p[3] & 0xFC) == 0x20);

    D_800EC414_gamePrim = prim;
    return p;
}

#undef s

#define s (sp.p)

u8 *Model_EmitF4_800191F8(u32 *ot, u8 *p, ProjVert *v) {
    EmitF4ScratchPtr sp = { (EmitF4Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b;
    u32 o0, o1, o2;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z, t;
    s32 i0, i1;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        w0 = w1 & 0xFFFF;
        a = v[a].sxy;
        b = v[b].sxy;
        gte_ldsxy01r(a, b);
        *(u32 *)&s->idx[2] = w1;
        w1 = w1 >> 16;
        w0 = v[w0].sxy;
        w1 = v[w1].sxy;
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        gte_ldsxy2r(w0);
        *(u32 *)&s->sxy[2] = w0;
        *(u32 *)&s->sxy[3] = w1;
        gte_nclip_bm();
        // do/while(0): loop-depth weight steers the scratch base into t2; needed for the byte match.
        // The two goto skip jump out of it (a continue inside would only end the do/while(0))
        do {
        x0 = s->sxy[0].vx;
        // word load + shifts (combine -> lh): no HI temp, so the then-branch reload survives cse
        x1 = (s32)(*(u32 *)&s->sxy[1].vx << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vx;
        }

        x2 = s->sxy[2].vx;
        x3 = (s32)(*(u32 *)&s->sxy[3].vx << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vx;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
        x0 = s->sxy[0].vy;
        x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vy;
        }

        x2 = s->sxy[2].vy;
        x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vy;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x100) goto skip;
        } while (0);

        gte_stopz_m(&s->opz);
        gte_ldsxy0_m(&s->sxy[3]);
        gte_nclip();
        gte_stopz(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].sz);
        gte_ldsz1_m(&v[i1].sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].sz);
        gte_ldsz3_m(&v[i1].sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);
        z = s->otz;
        if (z < 0x1B) { p += 0x10; continue; }
        if (!(s->emitFlags & 1) && z - s->fogStart > 0x100) { p += 0x10; continue; }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        switch (((s->opz >> 31) & 2) | (s->opz2 > 0)) {
        case 0:
            o0 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o0 = (u32)ot + (s->otz << 2);
            }

            {
                u32 t;
                t = getaddr24(o0);
                setaddr24m(o0, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (p[3] & 2) {
                *(u32 *)(prim + 4) = ((p[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 6;
                prim += 4;
            } else {
                prim[3] = 5;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            gte_strgb(prim + 4);
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            gte_stsxy3_f4x(prim);
            prim[7] = p[3];
            prim += 0x18;
            p += 0x10;
            break;
        case 1:
            o1 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o1 = (u32)ot + (s->otz << 2);
            }

            {
                u32 t;
                t = getaddr24(o1);
                setaddr24m(o1, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (s->w0[3] & 2) {
                *(u32 *)(prim + 4) = ((s->w0[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 5;
                prim += 4;
            } else {
                prim[3] = 4;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            {
            u32 q;
            q = *(u32 *)&s->sxy[0];
            gte_stsxy_mm(13, prim + 0xC);
            gte_stsxy_mm(14, prim + 0x10);
            *(u32 *)(prim + 8) = q;
            }

            gte_strgb(prim + 4);
            prim[7] = 0x20;
            prim += 0x14;
            { p += 0x10; continue; }
        case 2:
            o2 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o2 += s->otz << 2;
            }

            {
                u32 t;
                t = getaddr24(o2);
                setaddr24m(o2, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (s->w0[3] & 2) {
                *(u32 *)(prim + 4) = ((s->w0[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 5;
                prim += 4;
            } else {
                prim[3] = 4;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            gte_stsxy_mm(12, prim + 0x10);
            gte_stsxy_mm(13, prim + 8);
            gte_stsxy_mm(14, prim + 0xC);
            gte_strgb(prim + 4);
            prim[7] = 0x20;
            prim += 0x14;
            { p += 0x10; continue; }
        case 3:
        skip:
            p += 0x10;
            break;
        }
    } while ((p[3] & 0xFC) == 0x28);

    D_800EC414_gamePrim = prim;
    return p;
}

#undef s

#define s (sp.p)

u8 *Model_EmitFT3_8001980C(u32 *ot, u8 *p, ProjVert *v) {
    EmitTex3ScratchPtr sp = { (EmitTex3Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1; s16 x2;
    s32 mn, mx;
    s32 t;
    s32 i0, i1, i2;
    s32 my; s16 y2;
    s32 zb, zc, nr;
    u8 fl;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        a = v[a].sxy;
        b = v[b].sxy;
        c = w1 & 0xFFFF;
        *(u32 *)&s->idx[2] = w1;
        c = v[c].sxy;
        gte_ldsxy012(a, b, c);
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        *(u32 *)&s->sxy[2] = c;
        gte_nclip_b();
        x0 = s->sxy[0].vx;
        x1 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (x1 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (x1 < mn) mn = x1;
        } else {
            mx = mn;
            if (mx < x1) mx = x1;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) {
            p += 0x1C;
            continue;
        }

        gte_stopz(&s->opz);

        if (s->opz < 0) {
            p += 0x1C;
            continue;
        }

        x0 = s->sxy[0].vy;
        x1 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (x1 < x0) {
            my = mn;
            if (my < x0) my = x0;

            if (x1 < mn) mn = x1;
        } else {
            my = mn;
            if (my < x1) my = x1;

            if (x0 < mn) mn = x0;
        }

        if (my < 0 || mn > 0x100) {
            p += 0x1C;
            continue;
        }

        t = mx; // dead: keeps mx/my canonical over mn in cse; needed for the byte match
        t = my;
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) {
            p += 0x1C;
            continue;
        }

        nr = s->fogStart << 2;
        *(u32 *)s->w0 = *(u32 *)p;
        gte_ReadSZ123(x0, zb, zc);
        x0 = (x0 - nr) << 2;
        zb = (zb - nr) << 2;
        zc = (zc - nr) << 2;

        if (x0 < 0) x0 = 0;
        gte_ldsz1r(x0);

        if (zb < 0) zb = 0;
        gte_ldsz2r(zb);

        if (zc < 0) zc = 0;
        gte_ldsz3r(zc);

        if ((x0 == 0 && zb == 0 && zc == 0) || (x0 > 0x1000 && zb > 0x1000 && zc > 0x1000) || ((fl = s->emitFlags) & 1)) {
            s->mode = 0;
        } else if ((fl & 4) || (s->w0[3] & 2) || !s->w0[2]) {
            s->mode = 1;
        } else {
            s->mode = 3;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && s->mode == 0) {
            p += 0x1C;
            continue;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        s->tpage = *(u16 *)(p + 0x12);
        *(u32 *)s->ci = *(u32 *)(p + 0x18);

        if (s->mode != 0) {
            if (!(s->emitFlags & 4)) {
                x0 = s->w0[3];
                if (!(x0 & 2)) {
                    s->w0[3] = x0 | 2;

                    if (s->emitFlags & 8) {
                        s->tpage = s->tpage & 0xFF9F;
                    } else {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    }
                }
            }

            gte_ReadSZ1(t);
            gte_ldrgb_m(&s->cols[s->ci[0]]);
            gte_lddp_n(t);
            gte_dpcs();
            gte_strgb_m(prim + 4);
            gte_ReadSZ2(t);
            gte_lddp(t);
            gte_dpcs();
            gte_strgb_m(prim + 0x10);
            gte_ReadSZ3r(t);
            gte_stsxy1_mm(prim + 0x14);
            gte_lddp(t);
            gte_dpcs();
            gte_strgb_m(prim + 0x1C);
            gte_stsxy2_mm(prim + 0x20);
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
            *(u32 *)(prim + 0x18) = *(u16 *)(p + 0x10) | (s->tpage << 16);
            *(u16 *)(prim + 0x24) = *(u16 *)(p + 0x14);
            prim[3] = 9;
            prim[7] = (s->w0[3] & 3) | 0x34;
            addp((u32 *)((u32)ot + (s->otz << 2)), prim);
            prim += 0x28;

            if (s->mode & 2) {
                gte_ldRGB(-1);
                gte_ReadSZ1(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[0];
                gte_dpcs();
                *(u32 *)(prim + 0xC) = t;
                gte_strgb_m(prim + 8);
                gte_ReadSZ2(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[1];
                gte_dpcs();
                *(u32 *)(prim + 4) = 0xE1000240;
                prim[3] = 7;
                prim[0xB] = 0x32;
                *(u32 *)(prim + 0x14) = t;
                gte_strgb_m(prim + 0x10);
                gte_ReadSZ3r(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[2];
                gte_dpcs();
                *(u32 *)(prim + 0x1C) = t;
                gte_strgb_m(prim + 0x18);
                addp((u32 *)((u32)ot + (s->otz << 2)), prim);
                prim += 0x20;
            }
        } else {
            *(u32 *)(prim + 4) = *(u32 *)&s->cols[p[0x18]];
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            gte_stsxy1_mm(prim + 0x10);
            gte_stsxy2_mm(prim + 0x18);
            *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
            *(u32 *)(prim + 0x14) = *(u16 *)(p + 0x10) | (s->tpage << 16);
            *(u16 *)(prim + 0x1C) = *(u16 *)(p + 0x14);
            prim[3] = 7;
            prim[7] = s->w0[3];
            b = (u32)ot;

            if (!(s->emitFlags & 1)) {
                b += s->otz << 2;
            }

            {
                u32 t;
                t = getaddr24(b);
                setaddr24m(b, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            prim += 0x20;
        }

        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x24);

    D_800EC414_gamePrim = prim;
    return p;
}

#undef s

#define s (sp.p)

u8 *Model_EmitGT3_80019DFC(u32 *ot, u8 *p, ProjVert *v) {
    EmitTex3ScratchPtr sp = { (EmitTex3Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1; s16 x2;
    s32 mn, mx;
    s32 t;
    s32 i0, i1, i2;
    s32 my; s16 y2;
    s32 zb, zc, nr;
    u8 fl;
    s32 k1, k2;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        a = v[a].sxy;
        b = v[b].sxy;
        c = w1 & 0xFFFF;
        *(u32 *)&s->idx[2] = w1;
        c = v[c].sxy;
        gte_ldsxy012(a, b, c);
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        *(u32 *)&s->sxy[2] = c;
        gte_nclip_b();
        x0 = s->sxy[0].vx;
        x1 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (x1 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (x1 < mn) mn = x1;
        } else {
            mx = mn;
            if (mx < x1) mx = x1;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) { p += 0x1C; continue; }
        gte_stopz(&s->opz);

        if (s->opz < 0) { p += 0x1C; continue; }
        x0 = s->sxy[0].vy;
        x1 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (x1 < x0) {
            my = mn;
            if (my < x0) my = x0;

            if (x1 < mn) mn = x1;
        } else {
            my = mn;
            if (my < x1) my = x1;

            if (x0 < mn) mn = x0;
        }

        if (my < 0 || mn > 0x100) { p += 0x1C; continue; }
        t = mx; // dead: keeps mx/my canonical over mn in cse; needed for the byte match
        t = my;
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) { p += 0x1C; continue; } // own copy: p's ref count decides p/prim regs
        {
        u32 w_; u16 tp_;
        w_ = *(u32 *)p;
        tp_ = *(u16 *)(p + 0x12);
        *(u32 *)s->w0 = w_;
        nr = s->fogStart << 2;
        s->tpage = tp_;
        }

        gte_ReadSZ123(x0, zb, zc);
        x0 = (x0 - nr) << 2;
        zb = (zb - nr) << 2;
        zc = (zc - nr) << 2;

        if (x0 < 0) x0 = 0;
        gte_ldsz1r(x0);

        if (zb < 0) zb = 0;
        gte_ldsz2r(zb);

        if (zc < 0) zc = 0;
        gte_ldsz3r(zc);

        if ((x0 == 0 && zb == 0 && zc == 0) || (x0 > 0x1000 && zb > 0x1000 && zc > 0x1000) || ((fl = s->emitFlags) & 1)) {
            s->mode = 0;
        } else if ((fl & 4) || (s->w0[3] & 2) || !s->w0[2]) {
            s->mode = 1;
        } else {
            s->mode = 3;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && s->mode == 0) {
            p += 0x1C;
            continue;
        }

        *(u32 *)s->ci = *(u32 *)(p + 0x18);

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        if (s->mode != 0) {
            if (!(s->emitFlags & 4)) {
                x0 = s->w0[3];
                if (!(x0 & 2)) {
                    s->w0[3] = x0 | 2;
                    if (s->w0[2] != 0) {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    } else {
                        s->tpage = s->tpage & 0xFF9F;
                    }
                }
            }

            gte_ReadSZ1(t);
            gte_ldrgb_m(&s->cols[s->ci[0]]);
            gte_lddp_n(t);
            t = *(u32 *)&s->sxy[0];
            gte_dpcs();
            k1 = s->ci[1];
            *(u32 *)(prim + 8) = t;
            gte_strgb_m(prim + 4);
            gte_ReadSZ2(t);
            gte_ldrgb_m(&s->cols[k1]);
            gte_lddp_n(t);
            t = *(u32 *)&s->sxy[1];
            gte_dpcs();
            k2 = s->ci[2];
            prim[3] = 9;
            *(u32 *)(prim + 0x14) = t;
            gte_strgb_m(prim + 0x10);
            gte_ReadSZ3r(t);
            gte_ldrgb_m(&s->cols[k2]);
            gte_lddp_n(t);
            t = *(u32 *)&s->sxy[2];
            gte_dpcs();
            prim[7] = s->w0[3];
            *(u32 *)(prim + 0x20) = t;
            gte_strgb_m(prim + 0x1C);
            {
            u32 tp_, c_, w_, u_, u2_, j_, k_;
            c_ = s->clutOffset;
            w_ = *(u32 *)(p + 0xC);
            u_ = *(u16 *)(p + 0x10);
            tp_ = s->tpage;
            u2_ = *(u16 *)(p + 0x14);

            do {} while (0); // sched1 barrier; needed for the byte match
            j_ = w_ + (c_ << 16);
            k_ = u_ | (tp_ << 16);
            do {} while (0); // sched1 barrier; needed for the byte match
            *(u32 *)(prim + 0xC) = j_;
            *(u32 *)(prim + 0x18) = k_;
            *(u16 *)(prim + 0x24) = u2_;
            }

            addp((u32 *)((u32)ot + (s->otz << 2)), prim);
            prim += 0x28;

            if (s->mode & 2) {
                s32 t_;
                gte_ldRGB(-1);
                gte_ReadSZ1(t_);
                gte_lddp(t_);
                t_ = *(u32 *)&s->sxy[0];
                gte_dpcs();
                *(u32 *)(prim + 0xC) = t_;
                gte_strgb_m(prim + 8);
                gte_ReadSZ2(t_);
                gte_lddp(t_);
                t_ = *(u32 *)&s->sxy[1];
                gte_dpcs();
                prim[3] = 7;
                *(u32 *)(prim + 4) = 0xE1000240;
                prim[0xB] = 0x32;
                *(u32 *)(prim + 0x14) = t_;
                gte_strgb_m(prim + 0x10);
                gte_ReadSZ3r(t_);
                gte_lddp(t_);
                t_ = *(u32 *)&s->sxy[2];
                gte_dpcs();
                *(u32 *)(prim + 0x1C) = t_;
                gte_strgb_m(prim + 0x18);
                addp((u32 *)((u32)ot + (s->otz << 2)), prim);
                prim += 0x20;
                p += 0x1C;
                continue;
            }
        } else {
            gte_stsxy3_mm(prim + 8, prim + 0x14, prim + 0x20);
            {
            s32 k0, k1, k2;
            u32 c1_, c2_;
            k0 = s->ci[0];
            k1 = s->ci[1];
            k2 = s->ci[2];
            *(u32 *)(prim + 4) = *(u32 *)&s->cols[k0];
            c2_ = *(u32 *)&s->cols[k2];
            c1_ = *(u32 *)&s->cols[k1];
            prim[3] = 9;
            *(u32 *)(prim + 0x10) = c1_;
            *(u32 *)(prim + 0x1C) = c2_;
            }

            prim[7] = s->w0[3];
            {
            u32 tp_, c_, w_, u_, u2_, j_, k_;
            c_ = s->clutOffset;
            w_ = *(u32 *)(p + 0xC);
            u_ = *(u16 *)(p + 0x10);
            tp_ = s->tpage;
            u2_ = *(u16 *)(p + 0x14);

            do {} while (0); // sched1 barrier; needed for the byte match
            j_ = w_ + (c_ << 16);
            k_ = u_ | (tp_ << 16);
            do {} while (0); // sched1 barrier; needed for the byte match
            *(u32 *)(prim + 0xC) = j_;
            *(u32 *)(prim + 0x18) = k_;
            *(u16 *)(prim + 0x24) = u2_;
            }

            b = (u32)ot;

            if (!(s->emitFlags & 1)) {
                b += s->otz << 2;
            }

            {
                u32 t = getaddr24(b);
                setaddr24m(b, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            prim += 0x28;
            p += 0x1C;
            continue;
        }

        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x34);

    D_800EC414_gamePrim = prim;
    return p;
}

#undef s

// Flags7Model draw with emit mode 7: lights the colours, then the Model_EmitPrims prim-code dispatch inlined as a loop. Callers: RoomModels_Draw_80016F54 (room drawing) and three BNS segments.
void Model_DrawFlags7_8001A434(void *ot, void *verts, Flags7Model *model) {
    u8 *p;
    Flags7Scratch *s;
    CVECTOR *src;
    s32 i;
    s32 n;

    s = (Flags7Scratch *)0x1F800000;
    p = model->prims;
    ((Flags7Scratch *)0x1F800000)->emitFlags = 7;
    n = model->hdr->count;
    src = model->colors;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }
    while (1) {
        switch (p[3] & 0xFC) {
        case 0x20:
            p = Model_EmitF3_80018EC0(ot, p, verts);
            break;
        case 0x24:
            p = Model_EmitFT3_8001980C(ot, p, verts);
            break;
        case 0x28:
            p = Model_EmitF4_800191F8(ot, p, verts);
            break;
        case 0x2C:
            p = Model_EmitFT4_8001A5B8(ot, p, verts);
            break;
        case 0x30:
            p = Model_EmitG3_80018270(ot, p, verts);
            break;
        case 0x34:
            p = Model_EmitGT3_80019DFC(ot, p, verts);
            break;
        case 0x38:
            p = Model_EmitG4_80018624(ot, p, verts);
            break;
        case 0x3C:
            p = Model_EmitGT4_8001B3EC(ot, p, verts);
            break;
        default:
            return;
        }
    }
}

#define s (sp.p)
#define WK w
#define addp(o, p) { \
    u32 _t = getaddr24(o); \
    setaddr24m(o, (u32)(p) << 8); \
    setaddr24m(p, _t); \
}

u8 *Model_EmitFT4_8001A5B8(u32 *ot, u8 *p, ProjVertZ *v) {
    EmitFT4ScratchPtr sp = { (EmitFT4Scratch *)0x1F800000 };
    u8 *prim;

    QuadFT4 *w;
    u32 w0, w1;
    u32 a, b;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z0, z1, z2, z3, nr;
    s32 i0, i1;
    s32 depth;
    u32 o0, o1, o2;
    u32 t, t0, t1, t3;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        w0 = w1 & 0xFFFF;
        a = v[a].sxy;
        b = v[b].sxy;
        gte_ldsxy01r(a, b);
        *(u32 *)&s->idx[2] = w1;
        w1 = w1 >> 16;
        w0 = v[w0].sxy;
        w1 = v[w1].sxy;
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        gte_ldsxy2r(w0);
        *(u32 *)&s->sxy[2] = w0;
        *(u32 *)&s->sxy[3] = w1;
        gte_nclip_b();
        // do/while(0): loop-depth weight steers register allocation; needed for the byte match.
        // Inside it a continue would only leave the block, hence the goto skip.
        do {
        x0 = s->sxy[0].vx;
        x1 = *(s32 *)&s->sxy[0].vy >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vx;
        }

        x2 = s->sxy[2].vx;
        x3 = *(s32 *)&s->sxy[2].vy >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vx;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
        gte_stopz(&s->opz);
        gte_ldsxy0_p(&s->sxy[3]);
        gte_nclip();
        x0 = s->sxy[0].vy;
        x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vy;
        }

        x2 = s->sxy[2].vy;
        x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vy;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x100) goto skip;
        } while (0);

        {
        u32 r0, r1;
        r0 = *(u32 *)p;
        r1 = *(u16 *)(p + 0x12);
        *(u32 *)s->w0 = r0;
        s->tpage = r1;
        }

        gte_stopz(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].z.sz);
        gte_ldsz1_m(&v[i1].z.sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].z.sz);
        gte_ldsz3_m(&v[i1].z.sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) { p += 0x1C; continue; }
        nr = s->fogStart << 2;
        gte_ReadSZ4r(z0, z1, z2, z3);
        z0 = (z0 - nr) << 2;
        z1 = (z1 - nr) << 2;
        z2 = (z2 - nr) << 2;
        z3 = (z3 - nr) << 2;

        if (z0 < 0) z0 = 0;
        gte_ldszn_r(16, z0);

        if (z1 < 0) z1 = 0;
        gte_ldszn_r(17, z1);

        if (z2 < 0) z2 = 0;
        gte_ldszn_r(18, z2);

        if (z3 < 0) z3 = 0;
        gte_ldszn_r(19, z3);

        if (!(z0 != 0 || z1 != 0 || z2 != 0 || z3 != 0)
            || !(z0 < 0x1001 || z1 < 0x1001 || z2 < 0x1001 || z3 < 0x1001)
            || (s->emitFlags & 1)) {
            s->clip = 0;
        } else if (s->emitFlags & 4) {
            s->clip = 1;
        } else if (s->w0[3] & 2) {
            s->clip = 1;
        } else if (s->w0[2] != 0) {
            s->clip = 3;
        } else {
            s->clip = 1;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && !s->clip) { p += 0x1C; continue; }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        if (s->opz > 0) {
            if (s->opz2 < 0) {
                if (s->clip) {
                    if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                        s->w0[3] |= 2;
                        if (s->w0[2]) {
                            s->tpage = (s->tpage & 0xFF9F) | 0x20;
                        } else {
                            s->tpage &= 0xFF9F;
                        }
                    }

                    {
                        s32 zz;
                        *(u32 *)s->ci = *(u32 *)(p + 0x18);
                        gte_stszn_r(16, zz);
                        gte_ldrgb((CVECTOR *)((s->ci[0] << 2) + (u32)s));
                        gte_lddp_n(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 4);
                        gte_stszn_r(17, zz);
                        gte_stsxy_mm(12, prim + 0x2C);
                        gte_lddp(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_stsxy_mm(13, prim + 0x14);
                        gte_lddp(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 0x1C);
                        gte_stszn_r(19, zz);
                        gte_stsxy_mm(14, prim + 0x20);
                        gte_lddp(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 0x28);
                    }

                    *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
                    *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
                    *(u32 *)(prim + 0x18) = *(u16 *)(p + 0x10) | (s->tpage << 16);
                    *(u16 *)(prim + 0x24) = *(u16 *)(p + 0x14);
                    t0 = *(u16 *)(p + 0x16);
                    prim[3] = 0xC;
                    *(u16 *)(prim + 0x30) = t0;
                    prim[7] = s->w0[3] | 0x10;
                    addp(ot + s->otz, prim);
                    prim += 0x34;

                    if (!(s->clip & 2)) { p += 0x1C; continue; }
                    {
                        s32 zz;
                        gte_ldRGB(-1);
                        gte_stszn_r(16, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[0];
                        gte_dpcs();
                        *(u32 *)(prim + 0xC) = zz;
                        gte_strgb_m(prim + 8);
                        gte_stszn_r(17, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[1];
                        gte_dpcs();
                        *(u32 *)(prim + 4) = 0xE1000240;
                        prim[3] = 9;
                        prim[0xB] = 0x3A;
                        *(u32 *)(prim + 0x14) = zz;
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[2];
                        gte_dpcs();
                        *(u32 *)(prim + 0x1C) = zz;
                        gte_strgb_m(prim + 0x18);
                        gte_stszn_r(19, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[3];
                        gte_dpcs();
                        *(u32 *)(prim + 0x24) = zz;
                        gte_strgb_m(prim + 0x20);
                    }

                    addp(ot + s->otz, prim);
                    prim += 0x28;
                    { p += 0x1C; continue; }
                }

                if (s->opz - s->opz2 < 0x1388 || (s->w0[3] & 2) || (s->emitFlags & 2)) {
                    *(u32 *)(prim + 4) = *(u32 *)&s->cols[p[0x18]];
                    *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
                    gte_stsxy_mm(12, prim + 0x20);
                    gte_stsxy_mm(13, prim + 0x10);
                    gte_stsxy_mm(14, prim + 0x18);
                    *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
                    *(u32 *)(prim + 0x14) = *(u16 *)(p + 0x10) | (s->tpage << 16);
                    *(u16 *)(prim + 0x1C) = *(u16 *)(p + 0x14);
                    t1 = *(u16 *)(p + 0x16);
                    prim[3] = 9;
                    *(u16 *)(prim + 0x24) = t1;
                    prim[7] = s->w0[3];
                    o0 = (u32)ot;
                    if (!(s->emitFlags & 1)) o0 = (u32)ot + (s->otz << 2);
                    addp((u32 *)o0, prim);
                    prim += 0x28;
                    { p += 0x1C; continue; }
                }

                    w = (QuadFT4 *)(sp.i | 0x280);
                    {
                    s32 za, zd;
                    i0 = (s16)s->idx[2];
                    za = v[i0].z.h.z;
                    i1 = (s16)s->idx[3];
                    WK->v[2].zz.f.z = za;
                    za = v[i1].z.h.z;
                    i0 = (s16)s->idx[0];
                    WK->v[3].zz.f.z = za;
                    za = v[i0].z.h.z;
                    i1 = (s16)s->idx[1];
                    WK->v[0].zz.f.z = za;
                    {
                        u32 q2, q3, q0, q1;
                        q2 = *(u32 *)&s->sxy[2];
                        q3 = *(u32 *)&s->sxy[3];
                        q0 = *(u32 *)&s->sxy[0];
                        q1 = *(u32 *)&s->sxy[1];
                        zd = v[i1].z.h.z;
                        WK->v[2].sxy.w = q2;
                        WK->v[3].sxy.w = q3;
                        WK->v[0].sxy.w = q0;
                        WK->v[1].sxy.w = q1;
                        WK->v[1].zz.f.z = zd;
                    }

                    WK->rgb = *(u32 *)&s->cols[p[0x18]];
                    }

                    WK->uvc0 = *(u32 *)(p + 0xC);
                    WK->uvt1 = *(u32 *)(p + 0x10);
                    depth = 1;
                    {
                    s32 oz;
                    t = *(u32 *)(p + 0x14);
                    oz = s->opz;
                    WK->code = s->w0[3];
                    WK->uv23 = t;

                    if (oz >= 0x4E21) depth = 2;
                    }

                    prim = Model_SubdivFT4_8001E848(ot, prim, (SubdivQuadFT4 *)0x1F800280, depth);
                    { p += 0x1C; continue; }
            }

            if (s->clip) {
                if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                    s->w0[3] |= 2;
                    if (s->w0[2]) {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    } else {
                        s->tpage &= 0xFF9F;
                    }
                }

                {
                    s32 zz;
                    *(u32 *)s->ci = *(u32 *)(p + 0x18);
                    gte_stszn_r(16, zz);
                    gte_ldrgb((CVECTOR *)((s->ci[0] << 2) + (u32)s));
                    gte_lddp_n(zz);
                    gte_dpcs();
                    gte_strgb_m(prim + 4);
                    gte_stszn_r(17, zz);
                    gte_lddp_n(zz);
                    gte_dpcs();
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_stsxy_mm(13, prim + 0x14);
                    gte_lddp(zz);
                    gte_dpcs();
                    gte_strgb_m(prim + 0x1C);
                    gte_stsxy_mm(14, prim + 0x20);
                }

                *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
                *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
                *(u32 *)(prim + 0x18) = *(u16 *)(p + 0x10) | (s->tpage << 16);
                *(u16 *)(prim + 0x24) = *(u16 *)(p + 0x14);
                prim[3] = 9;
                prim[7] = (s->w0[3] & 3) | 0x34;
                addp(ot + s->otz, prim);
                prim += 0x28;

                if (!(s->clip & 2)) { p += 0x1C; continue; }
                {
                    s32 zz;
                    gte_ldRGB(-1);
                    gte_stszn_r(16, zz);
                    gte_lddp_n(zz);
                    zz = *(u32 *)&s->sxy[0];
                    gte_dpcs();
                    *(u32 *)(prim + 0xC) = zz;
                    gte_strgb_m(prim + 8);
                    gte_stszn_r(17, zz);
                    gte_lddp_n(zz);
                    zz = *(u32 *)&s->sxy[1];
                    gte_dpcs();
                    *(u32 *)(prim + 4) = 0xE1000240;
                    prim[3] = 7;
                    prim[0xB] = 0x32;
                    *(u32 *)(prim + 0x14) = zz;
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_lddp_n(zz);
                    zz = *(u32 *)&s->sxy[2];
                    gte_dpcs();
                    *(u32 *)(prim + 0x1C) = zz;
                    gte_strgb_m(prim + 0x18);
                }

                addp(ot + s->otz, prim);
                prim += 0x20;
                { p += 0x1C; continue; }
            }

            *(u32 *)(prim + 4) = *(u32 *)&s->cols[p[0x18]];
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
            *(u32 *)(prim + 0x14) = *(u16 *)(p + 0x10) | (s->tpage << 16);
            t3 = *(u16 *)(p + 0x14);
            prim[3] = 7;
            *(u16 *)(prim + 0x1C) = t3;
            prim[7] = s->w0[3] ^ 8;
            o1 = (u32)ot;
            if (!(s->emitFlags & 1)) o1 = (u32)ot + (s->otz << 2);
            addp((u32 *)o1, prim);
            prim += 0x20;
            { p += 0x1C; continue; }
        }

        if (s->opz2 >= 0) { p += 0x1C; continue; }

        if (s->clip) {
            if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                s->w0[3] |= 2;
                if (s->w0[2]) {
                    s->tpage = (s->tpage & 0xFF9F) | 0x20;
                } else {
                    s->tpage &= 0xFF9F;
                }
            }

            {
                s32 zz;
                *(u32 *)s->ci = *(u32 *)(p + 0x18);
                gte_stszn_r(17, zz);
                gte_ldrgb((CVECTOR *)((s->ci[0] << 2) + (u32)s));
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(prim + 4);
                gte_stszn_r(18, zz);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_stsxy_mm(13, prim + 8);
                gte_lddp(zz);
                gte_dpcs();
                gte_strgb_m(prim + 0x1C);
                gte_stsxy_mm(14, prim + 0x14);
                gte_stsxy_mm(12, prim + 0x20);
            }

            { u32 y1, y2, y3;
            y1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
            y2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
            y1 += s->clutOffset << 16;
            y3 = *(u16 *)(p + 0x16);
            prim[3] = 9;
            *(u32 *)(prim + 0xC) = y1;
            *(u32 *)(prim + 0x18) = y2;
            *(u16 *)(prim + 0x24) = y3;
            }

            prim[7] = (s->w0[3] & 3) | 0x34;
            addp(ot + s->otz, prim);
            prim += 0x28;

            if (!(s->clip & 2)) { p += 0x1C; continue; }
            {
                s32 zz;
                gte_ldRGB(-1);
                gte_stszn_r(17, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[1];
                gte_dpcs();
                *(u32 *)(prim + 0xC) = zz;
                gte_strgb_m(prim + 8);
                gte_stszn_r(18, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[2];
                gte_dpcs();
                *(u32 *)(prim + 4) = 0xE1000240;
                prim[3] = 7;
                prim[0xB] = 0x32;
                *(u32 *)(prim + 0x14) = zz;
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[3];
                gte_dpcs();
                *(u32 *)(prim + 0x1C) = zz;
                gte_strgb_m(prim + 0x18);
            }

            addp(ot + s->otz, prim);
            prim += 0x20;
            { p += 0x1C; continue; }
        }

        *(u32 *)(prim + 4) = *(u32 *)&s->cols[p[0x18]];
        gte_stsxy_mm(13, prim + 8);
        gte_stsxy_mm(14, prim + 0x10);
        gte_stsxy_mm(12, prim + 0x18);
        { u32 x1, x2, x3;
        x1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
        x2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
        x1 += s->clutOffset << 16;
        x3 = *(u16 *)(p + 0x16);
        prim[3] = 7;
        *(u32 *)(prim + 0xC) = x1;
        *(u32 *)(prim + 0x14) = x2;
        *(u16 *)(prim + 0x1C) = x3;
        }

        prim[7] = s->w0[3] ^ 8;
        o2 = (u32)ot;
        if (!(s->emitFlags & 1)) o2 += s->otz << 2;
        addp((u32 *)o2, prim);
        prim += 0x20;
    skip:
        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x2C);

    D_800EC414_gamePrim = prim;
    return p;
}

#undef s
#undef WK
#undef addp

#define s (sp.p)
#define WK w
#define addp(o, p) { \
    u32 _t = getaddr24(o); \
    setaddr24m(o, (u32)(p) << 8); \
    setaddr24m(p, _t); \
}
#define COL(k) ((CVECTOR *)((s->ci[k] << 2) + (u32)s))

u8 *Model_EmitGT4_8001B3EC(u32 *ot, u8 *p, ProjVertZ *v) {
    EmitGT4ScratchPtr sp = { (EmitGT4Scratch *)0x1F800000 };
    u8 *prim;
    QuadGT4 *w;
    u32 w0, w1;
    u32 a, b;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z0, z1, z2, z3, nr;
    s32 i0, i1;
    s32 depth;
    u32 o0, o1, o2;
    u32 t;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        w0 = w1 & 0xFFFF;
        a = v[a].sxy;
        b = v[b].sxy;
        gte_ldsxy01r(a, b);
        *(u32 *)&s->idx[2] = w1;
        w1 = w1 >> 16;
        w0 = v[w0].sxy;
        w1 = v[w1].sxy;
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        gte_ldsxy2r(w0);
        *(u32 *)&s->sxy[2] = w0;
        *(u32 *)&s->sxy[3] = w1;
        gte_nclip_b();
        // do/while(0) around the screen-bounds test: changes scheduling of the tests; needed for the byte match
        // (its two off-screen tests leave it with goto skip, since continue would only end the do/while(0))
        do {
        x0 = s->sxy[0].vx;
        x1 = *(s32 *)&s->sxy[0].vy >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vx;
        }

        x2 = s->sxy[2].vx;
        x3 = *(s32 *)&s->sxy[2].vy >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vx;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
        gte_stopz_m(&s->opz);
        gte_ldsxy0_m(&s->sxy[3]);
        gte_nclip();
        x0 = s->sxy[0].vy;
        x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vy;
        }

        x2 = s->sxy[2].vy;
        x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vy;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x100) goto skip;
        } while (0);

        {
        u32 r0, r1;
        r0 = *(u32 *)p;
        r1 = *(u16 *)(p + 0x12);
        *(u32 *)s->w0 = r0;
        s->tpage = r1;
        }

        gte_stopz_m(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].z.sz);
        gte_ldsz1_m(&v[i1].z.sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].z.sz);
        gte_ldsz3_m(&v[i1].z.sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) { p += 0x1C; continue; }
        nr = s->fogStart << 2;
        gte_ReadSZ4r(z0, z1, z2, z3);
        z0 = (z0 - nr) << 2;
        z1 = (z1 - nr) << 2;
        z2 = (z2 - nr) << 2;
        z3 = (z3 - nr) << 2;

        if (z0 < 0) z0 = 0;
        gte_ldszn_r(16, z0);

        if (z1 < 0) z1 = 0;
        gte_ldszn_r(17, z1);

        if (z2 < 0) z2 = 0;
        gte_ldszn_r(18, z2);

        if (z3 < 0) z3 = 0;
        gte_ldszn_r(19, z3);

        if (!(z0 != 0 || z1 != 0 || z2 != 0 || z3 != 0)
            || !(z0 < 0x1001 || z1 < 0x1001 || z2 < 0x1001 || z3 < 0x1001)
            || (s->emitFlags & 1)) {
            s->clip = 0;
        } else if (s->emitFlags & 4) {
            s->clip = 1;
        } else if (s->w0[3] & 2) {
            s->clip = 1;
        } else if (s->w0[2] != 0) {
            s->clip = 3;
        } else {
            s->clip = 1;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && !s->clip) { p += 0x1C; continue; }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        *(u32 *)s->ci = *(u32 *)(p + 0x18);

        if (s->opz > 0) {
            if (s->opz2 < 0) {
                if (s->clip) {
                    if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                        s->w0[3] |= 2;
                        if (s->w0[2]) {
                            s->tpage = (s->tpage & 0xFF9F) | 0x20;
                        } else {
                            s->tpage &= 0xFF9F;
                        }
                    }

                    {
                        u32 c; u32 ta0, ta1, ta2, ta3; u32 tb0, tb1, tb2, tb3; u32 tc0, tc1, tc2, tc3; s32 zz;
                        c = s->ci[0];
                        gte_stszn_r(16, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        // nested do/while(0): sched1 barrier, keeps this load ahead of the sxy[0] load; needed for the byte match
                        do { do { ta0 = *(u32 *)(p + 0xC); } while (0); } while (0);
                        tb0 = *(u32 *)&s->sxy[0];
                        gte_nop();
                        gte_dpcs_b();
                        tb3 = s->uvOffset;
                        c = s->ci[1];
                        *(u32 *)(prim + 0xC) = ta0 + tb3 + (s->clutOffset << 16);
                        *(u32 *)(prim + 8) = tb0;
                        gte_strgb_m(prim + 4);
                        gte_stszn_r(17, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        ta1 = *(u16 *)(p + 0x10);
                        tb1 = s->uvOffset;
                        gte_nop();
                        gte_dpcs_b();
                        c = s->ci[2];
                        *(u32 *)(prim + 0x18) = (ta1 + tb1) | (s->tpage << 16);
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        ta2 = *(u32 *)(p + 0x14);
                        tb2 = s->uvOffset;
                        gte_nop();
                        gte_dpcs_b();
                        c = s->ci[3];
                        tc2 = ta2 >> 16;
                        ta2 = ta2 & 0xFFFF;
                        *(u16 *)(prim + 0x24) = ta2 + tb2;
                        *(u16 *)(prim + 0x30) = tc2 + tb2;
                        gte_strgb_m(prim + 0x1C);
                        gte_stszn_r(19, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        prim[3] = 0xC;
                        gte_lddp(zz);
                        prim[7] = s->w0[3];
                        gte_dpcs_b();
                    }

                    addp(ot + s->otz, prim);
                    gte_strgb_m(prim + 0x28);
                    gte_stsxy_mm(12, prim + 0x2C);
                    gte_stsxy_mm(13, prim + 0x14);
                    gte_stsxy_mm(14, prim + 0x20);
                    prim += 0x34;

                    if (!(s->clip & 2)) { p += 0x1C; continue; }
                    {
                        s32 zz; u32 q1;
                        gte_ldRGB(-1);
                        gte_stszn_r(16, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[0];
                        q1 = *(u32 *)&s->sxy[1];
                        gte_nop();
                        gte_dpcs_b();
                        *(u32 *)(prim + 0xC) = zz;
                        *(u32 *)(prim + 0x14) = q1;
                        gte_strgb_m(prim + 8);
                        gte_stszn_r(17, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[2];
                        q1 = *(u32 *)&s->sxy[3];
                        gte_nop();
                        gte_dpcs_b();
                        *(u32 *)(prim + 4) = 0xE1000240;
                        prim[3] = 9;
                        prim[0xB] = 0x3A;
                        *(u32 *)(prim + 0x1C) = zz;
                        *(u32 *)(prim + 0x24) = q1;
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_lddp_n(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 0x18);
                        gte_stszn_r(19, zz);
                        gte_lddp_n(zz);
                        gte_dpcs();
                    }

                    addp(ot + s->otz, prim);
                    gte_strgb_m(prim + 0x20);
                    prim += 0x28;
                    { p += 0x1C; continue; }
                }

                if (s->opz - s->opz2 < 0x1388 || (s->w0[3] & 2) || (s->emitFlags & 2)) {
                    {
u32 k0,k1; u32 ca, cb;
k0 = s->ci[0]; k1 = s->ci[1];
ca = *(u32 *)((k0<<2)+(u32)s);
cb = *(u32 *)((k1<<2)+(u32)s);
*(u32 *)(prim + 4) = ca;
*(u32 *)(prim + 0x10) = cb;
k0 = s->ci[2]; k1 = s->ci[3];
ca = *(u32 *)((k0<<2)+(u32)s);
cb = *(u32 *)((k1<<2)+(u32)s);
*(u32 *)(prim + 0x1C) = ca;
*(u32 *)(prim + 0x28) = cb;
                    }

                    {
                        u32 uo, c0, c1, xy;
                        uo = s->uvOffset;
                        c0 = *(u32 *)(p + 0xC) + uo + (s->clutOffset << 16);
                        xy = *(u32 *)&s->sxy[0];
                        c1 = (*(u16 *)(p + 0x10) + uo) | (s->tpage << 16);
                        *(u32 *)(prim + 0xC) = c0;
                        *(u32 *)(prim + 0x18) = c1;
                        *(u32 *)(prim + 8) = xy;
                    }

                    {
                        u32 uo, uv;
                        uo = s->uvOffset;
                        uv = *(u32 *)(p + 0x14);
                        gte_stsxy_mm(12, prim + 0x2C);
                        gte_stsxy_mm(13, prim + 0x14);
                        gte_stsxy_mm(14, prim + 0x20);
                        // do/while(0): sched1 barrier around the prim + 0x30 / code stores; needed for the byte match
                        do {
                        *(u16 *)(prim + 0x30) = (uv >> 16) + uo;
                        prim[3] = 0xC;
                        } while (0);

                        *(u16 *)(prim + 0x24) = uv + uo;
                    }

                    prim[7] = s->w0[3];
                    o0 = (u32)ot;
                    if (!(s->emitFlags & 1)) o0 = (u32)ot + (s->otz << 2);
                    addp((u32 *)o0, prim);
                    prim += 0x34;
                    { p += 0x1C; continue; }
                }

                    w = (QuadGT4 *)(sp.i | 0x280);
                    {
                    s32 za, zd, zb;
                    u32 ca, cb;
                    u32 k0, k1;
                    u32 *pa, *pb;
                    u16 *zp;
                    u32 ka, kb;
                    u32 x2, x3;
                    s32 off;
                    s32 z2;
                    k0 = s->ci[0];
                    k1 = s->ci[1];
                    x2 = s->idx[2];
                    // empty do/while: scheduling barrier between the loads and the address math
                    do {} while (0);
                    // corner 2/3 z: vertex index (s16) * 8 as a byte offset into v, +4 = z
                    ka = k0 << 2;
                    kb = k1 << 2;
                    off = (s32)(x2 << 16) >> 13;
                    zp = (u16 *)(off + (u32)v + 4);
                    pa = (u32 *)(ka + (u32)s);
                    pb = (u32 *)(kb + (u32)s);
                    // do/while(0) wrappers: scheduling barriers
                    do { k0 = s->ci[2]; } while (0);
                    z2 = *zp;
                    x3 = s->idx[3];
                    do { k1 = s->ci[3]; } while (0);
                    zp = (u16 *)(((s32)(x3 << 16) >> 13) + (u32)v + 4);
                    WK->v[2].zz.f.z = z2;
                    zb = *zp;
                    WK->v[3].zz.f.z = zb;
                    ca = *pa;
                    cb = *pb;
                    WK->col[0] = ca;
                    ca = *(u32 *)((k0 << 2) + (u32)s);
                    WK->col[1] = cb;
                    i0 = (s16)s->idx[0];
                    cb = *(u32 *)((k1 << 2) + (u32)s);
                    za = v[i0].z.h.z;
                    i1 = (s16)s->idx[1];
                    WK->v[0].zz.f.z = za;
                    {
                        u32 q2, q3, q0, q1;
                        q2 = *(u32 *)&s->sxy[2];
                        q3 = *(u32 *)&s->sxy[3];
                        q0 = *(u32 *)&s->sxy[0];
                        q1 = *(u32 *)&s->sxy[1];
                        zd = v[i1].z.h.z;
                        WK->col[2] = ca;
                        WK->col[3] = cb;
                        WK->v[2].sxy.w = q2;
                        WK->v[3].sxy.w = q3;
                        WK->v[0].sxy.w = q0;
                        WK->v[1].sxy.w = q1;
                        WK->v[1].zz.f.z = zd;
                    }
                    }

                    WK->uvc0 = *(u32 *)(p + 0xC);
                    WK->uvt1 = *(u32 *)(p + 0x10);
                    depth = 1;
                    {
                    s32 oz;
                    t = *(u32 *)(p + 0x14);
                    oz = s->opz;
                    WK->code = s->w0[3];
                    WK->uv23 = t;

                    if (oz >= 0x4E21) depth = 2;
                    }

                    prim = Model_SubdivGT4_8001DB94(ot, prim, (SubdivQuadGT4 *)0x1F800280, depth);
                    { p += 0x1C; continue; }
            }

            if (s->clip) {
                if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                    s->w0[3] |= 2;
                    if (s->w0[2]) {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    } else {
                        s->tpage &= 0xFF9F;
                    }
                }

                {
                    s32 zz; u32 ta, tb, tc, c; u32 a1_, b1_, c1_; u32 a3_, c3_;
                    c = s->ci[0];
                    gte_stszn_r(16, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    gte_lddp_n(zz);
                    a1_ = *(u32 *)&s->sxy[0];
                    b1_ = *(u32 *)&s->sxy[1];
                    gte_nop();
                    gte_dpcs_b();
                    c = s->ci[1];
                    c1_ = *(u32 *)&s->sxy[2];
                    *(u32 *)(prim + 8) = a1_;
                    *(u32 *)(prim + 0x14) = b1_;
                    *(u32 *)(prim + 0x20) = c1_;
                    gte_strgb_m(prim + 4);
                    gte_stszn_r(17, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    prim[3] = 9;
                    gte_lddp(zz);
                    ta = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
                    gte_dpcs_b();
                    ta += s->uvOffset;
                    c = s->ci[2];
                    *(u32 *)(prim + 0xC) = ta;
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    gte_lddp_n(zz);
                    a3_ = *(u16 *)(p + 0x10);
                    c = s->uvOffset;
                    gte_nop();
                    gte_dpcs_b();
                    a3_ = a3_ | (s->tpage << 16);
                    o2 = *(u16 *)(p + 0x14);
                    a3_ += c;
                    o2 += c;
                    *(u32 *)(prim + 0x18) = a3_;
                    *(u16 *)(prim + 0x24) = o2;
                    gte_strgb_m(prim + 0x1C);
                }

                prim[7] = s->w0[3] ^ 8;
                addp(ot + s->otz, prim);
                prim += 0x28;

                if (!(s->clip & 2)) { p += 0x1C; continue; }
                {
                    s32 zz; u32 q1, q2;
                    gte_ldRGB(-1);
                    gte_stszn_r(16, zz);
                    gte_lddp_n(zz);
                    zz = *(u32 *)&s->sxy[0];
                    q1 = *(u32 *)&s->sxy[1];
                    gte_nop();
                    gte_dpcs_b();
                    q2 = *(u32 *)&s->sxy[2];
                    *(u32 *)(prim + 0xC) = zz;
                    *(u32 *)(prim + 0x14) = q1;
                    *(u32 *)(prim + 0x1C) = q2;
                    gte_strgb_m(prim + 8);
                    gte_stszn_r(17, zz);
                    gte_lddp_n(zz);
                    gte_dpcs();
                    prim[3] = 7;
                    *(u32 *)(prim + 4) = 0xE1000240;
                    prim[0xB] = 0x32;
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_lddp_n(zz);
                    gte_dpcs();
                }

                addp(ot + s->otz, prim);
                gte_strgb_m(prim + 0x18);
                prim += 0x20;
                { p += 0x1C; continue; }
            }

            {
                u32 k0, k1, k2; u32 ca, cb;
                k0 = s->ci[0];
                k1 = s->ci[1];
                ca = *(u32 *)((k0 << 2) + (u32)s);
                k2 = s->ci[2];
                *(u32 *)(prim + 4) = ca;
                ca = *(u32 *)((k2 << 2) + (u32)s);
                cb = *(u32 *)((k1 << 2) + (u32)s);
                *(u32 *)(prim + 0x10) = cb;
                *(u32 *)(prim + 0x1C) = ca;
            }

            {
                u32 xy = *(u32 *)&s->sxy[0];
                gte_stsxy_mm(13, prim + 0x14);
                gte_stsxy_mm(14, prim + 0x20);
                *(u32 *)(prim + 8) = xy;
            }

            {
                u32 x1_, x2_, x3_;
                x1_ = *(u32 *)(p + 0xC);
                x2_ = *(u16 *)(p + 0x10) | (s->tpage << 16);
                x1_ += s->clutOffset << 16;
                x3_ = *(u16 *)(p + 0x14);
                prim[3] = 9;
                *(u32 *)(prim + 0xC) = x1_;
                *(u32 *)(prim + 0x18) = x2_;
                *(u16 *)(prim + 0x24) = x3_;
            }

            prim[7] = s->w0[3] ^ 8;
            o1 = (u32)ot;
            if (!(s->emitFlags & 1)) o1 = (u32)ot + (s->otz << 2);
            addp((u32 *)o1, prim);
            prim += 0x28;
            { p += 0x1C; continue; }
        }

        if (s->opz2 >= 0) { p += 0x1C; continue; }

        if (s->clip) {
            if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                s->w0[3] |= 2;
                if (s->w0[2]) {
                    s->tpage = (s->tpage & 0xFF9F) | 0x20;
                } else {
                    s->tpage &= 0xFF9F;
                }
            }

            {
                s32 zz; u32 ta, tb, tc, c;
                c = s->ci[1];
                gte_stszn_r(17, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                gte_lddp_n(zz);
                ta = *(u32 *)&s->sxy[1];
                tb = *(u32 *)&s->sxy[2];
                gte_nop();
                gte_dpcs_b();
                c = s->ci[2];
                tc = *(u32 *)&s->sxy[3];
                *(u32 *)(prim + 8) = ta;
                *(u32 *)(prim + 0x14) = tb;
                *(u32 *)(prim + 0x20) = tc;
                gte_strgb_m(prim + 4);
                gte_stszn_r(18, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                gte_lddp_n(zz);
                {
                    u32 y1, y2, y3;
                    y1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
                    gte_dpcs_b();
                    y1 += s->clutOffset << 16;
                    y2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
                    y3 = *(u16 *)(p + 0x16);
                    *(u32 *)(prim + 0xC) = y1;
                    *(u32 *)(prim + 0x18) = y2;
                    *(u16 *)(prim + 0x24) = y3;
                }

                c = s->ci[3];
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                prim[3] = 9;
                gte_lddp(zz);
                prim[7] = s->w0[3] ^ 8;
                gte_dpcs_b();
            }

            addp(ot + s->otz, prim);
            gte_strgb_m(prim + 0x1C);
            prim += 0x28;

            if (!(s->clip & 2)) { p += 0x1C; continue; }
            {
                s32 zz; u32 q1;
                gte_ldRGB(-1);
                gte_stszn_r(17, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[1];
                q1 = *(u32 *)&s->sxy[2];
                gte_nop();
                gte_dpcs_b();
                *(u32 *)(prim + 0xC) = zz;
                *(u32 *)(prim + 0x14) = q1;
                gte_strgb_m(prim + 8);
                gte_stszn_r(18, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[3];
                gte_dpcs();
prim[3] = 7;
*(u32 *)(prim + 4) = 0xE1000240;
prim[0xB] = 0x32;
*(u32 *)(prim + 0x1C) = zz;
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_lddp_n(zz);
                gte_dpcs();
            }

            addp(ot + s->otz, prim);
            gte_strgb_m(prim + 0x18);
            prim += 0x20;
            { p += 0x1C; continue; }
        }

        {
            u32 k0, k1, k2; u32 ca, cb;
            k0 = s->ci[1];
            k1 = s->ci[2];
            ca = *(u32 *)((k0 << 2) + (u32)s);
            k2 = s->ci[3];
            *(u32 *)(prim + 4) = ca;
            ca = *(u32 *)((k2 << 2) + (u32)s);
            cb = *(u32 *)((k1 << 2) + (u32)s);
            *(u32 *)(prim + 0x10) = cb;
            *(u32 *)(prim + 0x1C) = ca;
        }

        gte_stsxy_mm(13, prim + 8);
        gte_stsxy_mm(14, prim + 0x14);
        gte_stsxy_mm(12, prim + 0x20);
        { u32 x1, x2, x3;
        x1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
        x2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
        x1 += s->clutOffset << 16;
        x3 = *(u16 *)(p + 0x16);
        prim[3] = 9;
        *(u32 *)(prim + 0xC) = x1;
        *(u32 *)(prim + 0x18) = x2;
        *(u16 *)(prim + 0x24) = x3;
        }

        prim[7] = s->w0[3] ^ 8;
        o2 = (u32)ot;
        if (!(s->emitFlags & 1)) o2 += s->otz << 2;
        addp((u32 *)o2, prim);
        prim += 0x28;
    skip:
        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x3C);

    D_800EC414_gamePrim = prim;
    return p;
}

// ---- Screen-space drawers ------------------------------------------------

#undef s
#undef WK
#undef addp
#undef COL

// Emits each visible face (faces with every vertex past x 0x180 or y 0x100, back-facing ones and ones whose first vertex
// has sz < 0x1B are skipped) as FT3/FT4 textured from the framebuffer being drawn into (tpage 0x101/0x111 = VRAM y
// 0/0x100 for bufIdx 0/1, db[bufIdx]'s draw area per Gfx_InitBuffers; u = screen x / 2 + 0x20, v = screen y). Stops at
// the first prim code outside 0x20-0x3C. No callers.
void Model_DrawScreenTex_8001C308(u32 *ot, ProjVertS16 *v, PrimListModel *m) {
    ScreenTexScratch *s;
    u8 *p;
    u8 *prim;
    s32 z;
    s32 zq;
    s32 t;
    s32 tp;

    s = (ScreenTexScratch *)0x1F800000;
    prim = D_800EC410_game.prim;
    tp = 0x101;
    p = m->prims;

    if (D_800EC410_game.bufIdx != 0) {
        tp = 0x111;
    }

    for (;;) {
        switch (p[3] & 0xFC) {
        case 0x20:
        case 0x24:
        case 0x30:
        case 0x34:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            z = ((v[s->idx[0]].sz >> 2) + (v[s->idx[1]].sz >> 2) + (v[s->idx[2]].sz >> 2)) / 3;
            s->otz = z;

            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            gte_stsxy3_ft3(prim);
            ((PolyFT3 *)prim)->len = 7;
            ((PolyFT3 *)prim)->code = 0x25;
            ((PolyFT3 *)prim)->tpage = tp;
            ((PolyFT3 *)prim)->u0 = ((PolyFT3 *)prim)->x0 / 2 + 0x20;
            ((PolyFT3 *)prim)->v0 = ((PolyFT3 *)prim)->y0;
            ((PolyFT3 *)prim)->u1 = ((PolyFT3 *)prim)->x1 / 2 + 0x20;
            ((PolyFT3 *)prim)->v1 = ((PolyFT3 *)prim)->y1;
            ((PolyFT3 *)prim)->u2 = ((PolyFT3 *)prim)->x2 / 2 + 0x20;
            ((PolyFT3 *)prim)->v2 = ((PolyFT3 *)prim)->y2;
            prim += sizeof(PolyFT3);
            p += p[1] * 4;
            continue;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            s->idx[3] = ((u16 *)p)[5];
            s->sxy[3] = v[s->idx[3]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) & ((s->sxy[3] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100) & ((s->sxy[3] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            zq = (v[s->idx[0]].sz >> 4) + (v[s->idx[1]].sz >> 4) + (v[s->idx[2]].sz >> 4) + (v[s->idx[3]].sz >> 4);
            s->otz = zq;

            if (zq >= 0) {
                if (zq < 0xFC0) {
                    t = zq;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            gte_stsxy3_ft4(prim);
            *(u32 *)&((PolyFT4 *)prim)->x3 = s->sxy[3];
            ((PolyFT4 *)prim)->len = 9;
            ((PolyFT4 *)prim)->code = 0x2D;
            ((PolyFT4 *)prim)->tpage = tp;
            ((PolyFT4 *)prim)->u0 = ((PolyFT4 *)prim)->x0 / 2 + 0x20;
            ((PolyFT4 *)prim)->v0 = ((PolyFT4 *)prim)->y0;
            ((PolyFT4 *)prim)->u1 = ((PolyFT4 *)prim)->x1 / 2 + 0x20;
            ((PolyFT4 *)prim)->v1 = ((PolyFT4 *)prim)->y1;
            ((PolyFT4 *)prim)->u2 = ((PolyFT4 *)prim)->x2 / 2 + 0x20;
            ((PolyFT4 *)prim)->v2 = ((PolyFT4 *)prim)->y2;
            ((PolyFT4 *)prim)->u3 = ((PolyFT4 *)prim)->x3 / 2 + 0x20;
            ((PolyFT4 *)prim)->v3 = ((PolyFT4 *)prim)->y3;
            prim += sizeof(PolyFT4);
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = prim;
}

void Model_DrawWireframe_8001C938(u32 *ot, ProjVertS16 *v, PrimListModel *m) {
    ScreenTexScratch *s;
    u8 *p;
    u8 *prim;
    s32 z;
    s32 zq;
    s32 t;

    s = (ScreenTexScratch *)0x1F800000;
    prim = D_800EC414_gamePrim;
    p = m->prims;

    for (;;) {
        switch (p[3] & 0xFC) {
        case 0x20:
        case 0x24:
        case 0x30:
        case 0x34:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            z = ((v[s->idx[0]].sz >> 2) + (v[s->idx[1]].sz >> 2) + (v[s->idx[2]].sz >> 2)) / 3;
            s->otz = z;

            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            gte_stsxy3_lf4(prim);
            ((LineF4 *)prim)->len = 6;
            ((LineF4 *)prim)->code = 0x4C;
            ((LineF4 *)prim)->term = 0x55555555;
            ((LineF4 *)prim)->r0 = 0;
            ((LineF4 *)prim)->g0 = 0xFF;
            ((LineF4 *)prim)->b0 = 0;
            prim += sizeof(LineF4);
            p += p[1] * 4;
            continue;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            s->idx[3] = ((u16 *)p)[5];
            s->sxy[3] = v[s->idx[3]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) & ((s->sxy[3] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100) & ((s->sxy[3] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            zq = (v[s->idx[0]].sz >> 4) + (v[s->idx[1]].sz >> 4) + (v[s->idx[2]].sz >> 4) + (v[s->idx[3]].sz >> 4);
            s->otz = zq;

            if (zq >= 0) {
                if (zq < 0xFC0) {
                    t = zq;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            ((LineF5 *)prim)->r0 = 0;
            ((LineF5 *)prim)->g0 = 0xFF;
            ((LineF5 *)prim)->b0 = 0;
            gte_stsxy3_lf5(prim);
            ((LineF5 *)prim)->xy2 = s->sxy[3];
            ((LineF5 *)prim)->len = 7;
            ((LineF5 *)prim)->code = 0x4C;
            ((LineF5 *)prim)->term = 0x55555555;
            prim += sizeof(LineF5);
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = prim;
}

void Model_DrawEnvMap_8001CE74(u32 *ot, ProjVertXY *v, PrimListModel *m) {
    u8 *p;
    EnvMapScratch *s;
    PolyFT4Words *prim;
    u32 *o;
    s32 z;
    s32 zq;
    s32 t;
    s32 tq;
    s32 tp;
    s32 cl;

    p = m->prims;
    prim = (PolyFT4Words *)D_800EC414_gamePrim;
    s = (EnvMapScratch *)0x1F800000;
    tp = 0x3D;
    cl = 0x7037;

    for (;;) {
        switch (p[3] & 0xFC) {
        case 0x20:
        case 0x24:
        case 0x30:
        case 0x34:
            s->idx[0] = ((u16 *)p)[2];
            *(u32 *)&s->sxy[0] = *(u32 *)&v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            *(u32 *)&s->sxy[1] = *(u32 *)&v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            *(u32 *)&s->sxy[2] = *(u32 *)&v[s->idx[2]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if ((s->sxy[0].x > 0x180) & (s->sxy[1].x > 0x180) & (s->sxy[2].x > 0x180) ||
                (s->sxy[0].y > 0x100) & (s->sxy[1].y > 0x100) & (s->sxy[2].y > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            z = ((v[s->idx[0]].sz >> 2) + (v[s->idx[1]].sz >> 2) + (v[s->idx[2]].sz >> 2)) / 3;
            s->otz = z;

            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((s->flags & 1) ? ot : ot + t, prim);
            gte_stsxy3_ft3(prim);
            prim->len = 7;
            prim->code = 0x25;
            prim->tpage = tp;
            prim->clut = cl;
            prim->uv0 = D_800EA126_vertWorkUV[s->idx[0]].uv;
            prim->uv1 = D_800EA126_vertWorkUV[s->idx[1]].uv;
            prim->uv2 = D_800EA126_vertWorkUV[s->idx[2]].uv;
            prim = (PolyFT4Words *)((u8 *)prim + 0x20);
            p += p[1] * 4;
            continue;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            s->idx[0] = ((u16 *)p)[2];
            *(u32 *)&s->sxy[0] = *(u32 *)&v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            *(u32 *)&s->sxy[1] = *(u32 *)&v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            *(u32 *)&s->sxy[2] = *(u32 *)&v[s->idx[2]].sxy;
            s->idx[3] = ((u16 *)p)[5];
            *(u32 *)&s->sxy[3] = *(u32 *)&v[s->idx[3]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if ((s->sxy[0].x > 0x180) & (s->sxy[1].x > 0x180) & (s->sxy[2].x > 0x180) & (s->sxy[3].x > 0x180) ||
                (s->sxy[0].y > 0x100) & (s->sxy[1].y > 0x100) & (s->sxy[2].y > 0x100) & (s->sxy[3].y > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);
            gte_ldsxy0(*(u32 *)&s->sxy[3]);
            gte_nclip();

            if (v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz2);

            if (s->opz < 0 && s->opz2 > 0) {
                p += p[1] * 4;
                continue;
            }

            zq = (v[s->idx[0]].sz >> 4) + (v[s->idx[1]].sz >> 4) + (v[s->idx[2]].sz >> 4) + (v[s->idx[3]].sz >> 4);
            s->otz = zq;

            if (zq >= 0) {
                if (zq < 0xFC0) {
                    tq = zq;
                } else {
                    tq = 0xFBF;
                }
            } else {
                tq = 0;
            }

            s->otz = tq;
            o = ot;

            if (!(s->flags & 1)) {
                o += tq;
            }

            addp(o, prim);
            prim->xy0 = *(u32 *)&s->sxy[0];
            gte_stsxy3(&prim->xy3, &prim->xy1, &prim->xy2);
            prim->len = 9;
            prim->code = 0x2D;
            prim->tpage = tp;
            prim->clut = cl;
            prim->uv0 = D_800EA126_vertWorkUV[s->idx[0]].uv;
            prim->uv1 = D_800EA126_vertWorkUV[s->idx[1]].uv;
            prim->uv2 = D_800EA126_vertWorkUV[s->idx[2]].uv;
            prim->uv3 = D_800EA126_vertWorkUV[s->idx[3]].uv;
            prim++;
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = (u8 *)prim;
}

void Model_RainbowColours_8001D4C8(RainbowVert *vtx, s32 count) {
    s32 i;
    s32 *dst;
    s32 base;
    s32 v;

    dst = (s32 *)D_800EA120_vertWork;
    base = D_800EC410_game.frame;

    for (i = 0; i < count; i++) {
        v = base + vtx->sy;
        vtx++;
        v = v % 20;
        *dst = D_800AE940_rainbowColours[v];
        dst++;
    }
}

#define s (sp.p)

void Model_DrawRainbow_8001D550(u32 *ot, ProjVertS16 *v, RainbowModel *obj) {
    RainbowScratchPtr sp = { (RainbowScratch *)0x1F800000 };
    u8 *prim;
    PrimHead *p;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s16 y2; s16 x2t;
    s32 z, za, t;
    u32 o;
    u32 u1;

    prim = D_800EC414_gamePrim;
    p = obj->p;

    for (;;) {
        switch ((p->code & 0xFC) - 0x20) {
        case 0:
        case 4:
        case 16:
        case 20:
            c = p->w1;
            w0 = p->w2;
            a = c & 0xFFFF;
            w1 = c >> 16;
            *(u32 *)&s->idx[0] = c;
            a = v[a].sxy;
            w1 = v[w1].sxy;
            c = w0 & 0xFFFF;
            *(u32 *)&s->idx[2] = w0;
            c = v[c].sxy;
            gte_ldsxy012(a, w1, c);
            *(u32 *)&s->sxy[0] = a;
            *(u32 *)&s->sxy[1] = w1;
            *(u32 *)&s->sxy[2] = c;
            gte_nclip_b();
            z = s->sxy[0].vx;
            mx = s->sxy[1].vx;
            x2t = s->sxy[2].vx;
            x3 = x2t;

            if (mx < z) {
                x0 = x3;
                if (x0 < z) x0 = z;

                if (mx < x3) x3 = mx;
            } else {
                x0 = x3;
                if (x0 < mx) x0 = mx;

                if (z < x3) x3 = z;
            }

            if (x0 < 0 || x3 > 0x180) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            z = s->sxy[0].vy;
            mx = s->sxy[1].vy;
            y2 = s->sxy[2].vy;
            x3 = y2;

            if (mx < z) {
                x0 = x3;
                if (x0 < z) x0 = z;

                if (mx < x3) x3 = mx;
            } else {
                x0 = x3;
                if (x0 < mx) x0 = mx;

                if (z < x3) x3 = z;
            }

            if (x0 < 0 || x3 > 0x100) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz(&s->opz);

            if (s->opz < 0 || v[(s16)s->idx[0]].sz < 0x1B) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            {
                ProjVertS16 *q0, *q1, *q2;
                q0 = (ProjVertS16 *)(s->idx[0] << 3);
                q1 = (ProjVertS16 *)(s->idx[1] << 3);
                q2 = (ProjVertS16 *)(s->idx[2] << 3);
                q0 = (ProjVertS16 *)((u32)q0 + (u32)v);
                q1 = (ProjVertS16 *)((u32)q1 + (u32)v);
                q2 = (ProjVertS16 *)((u32)q2 + (u32)v);
                avsz3_cpu(q0, q1, q2, s->otz);
            }

            za = s->otz;
            if (za >= 0) {
                if (za < 0xFC0) {
                    t = za;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            o = (u32)ot + (t << 2);
            z = getaddr24(o);
            setaddr24m(o, (u32)prim << 8);
            setaddr24m(prim, z);
            gte_stsxy_mm(12, prim + 0x8);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            *(u32 *)(prim + 0x4) = D_800EA120_vertWork[(s16)s->idx[0]];
            *(u32 *)(prim + 0xC) = D_800EA120_vertWork[(s16)s->idx[1]];
            t = D_800EA120_vertWork[(s16)s->idx[2]];
            prim[3] = 6;
            prim[7] = 0x30;
            *(u32 *)(prim + 0x14) = t;
            prim += 0x1C;
            p = (PrimHead *)((u8 *)p + (p->len << 2));
            continue;
        case 8:
        case 12:
        case 24:
        case 28:
            w0 = p->w1;
            w1 = p->w2;
            a = w0 & 0xFFFF;
            b = w0 >> 16;
            *(u32 *)&s->idx[0] = w0;
            w0 = w1 & 0xFFFF;
            a = v[a].sxy;
            b = v[b].sxy;
            gte_ldsxy01r(a, b);
            *(u32 *)&s->idx[2] = w1;
            w1 = w1 >> 16;
            w0 = v[w0].sxy;
            w1 = v[w1].sxy;
            *(u32 *)&s->sxy[0] = a;
            *(u32 *)&s->sxy[1] = b;
            gte_ldsxy2r(w0);
            *(u32 *)&s->sxy[2] = w0;
            *(u32 *)&s->sxy[3] = w1;
            gte_nclip_b();
            x0 = s->sxy[0].vx;
            //  high half of the (never stored) unaligned word at sxy[0].vy: lh with no HI temp,
            //            so the then-branch reload of sxy[1].vx survives cse
        x1 = *(s32 *)&s->sxy[0].vy >> 16;
            if (x1 < x0) {
                x1 = x0;
                x0 = s->sxy[1].vx;
            }

            x2 = s->sxy[2].vx;
            x3 = *(s32 *)&s->sxy[2].vy >> 16;
            if (x3 < x2) {
                x3 = x2;
                x2 = s->sxy[3].vx;
            }

            mx = x3;
            if (mx < x1) mx = x1;
            mn = x2;
            if (x0 < mn) mn = x0;
            if (mx < 0 || mn > 0x180) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz_m(&s->opz);
            gte_ldsxy0_m(&s->sxy[3]);
            gte_nclip();
            x0 = s->sxy[0].vy;
            x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
            if (x1 < x0) {
                x1 = x0;
                x0 = s->sxy[1].vy;
            }

            x2 = s->sxy[2].vy;
            x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
            if (x3 < x2) {
                x3 = x2;
                x2 = s->sxy[3].vy;
            }

            mx = x3;
            if (mx < x1) mx = x1;
            mn = x2;
            if (x0 < mn) mn = x0;
            if (mx < 0 || mn > 0x100) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            if (v[(s16)s->idx[0]].sz < 0x1B) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz(&s->opz2);

            if (s->opz < 0 && s->opz2 > 0) { p = (PrimHead *)((u8 *)p + (p->len << 2)); continue; }
            {
                ProjVertS16 *q0, *q1, *q2, *q3;
                q0 = (ProjVertS16 *)(s->idx[0] << 3);
                q1 = (ProjVertS16 *)(s->idx[1] << 3);
                q0 = (ProjVertS16 *)((u32)q0 + (u32)v);
                q1 = (ProjVertS16 *)((u32)q1 + (u32)v);
                avsz2_cpu(q0, q1);
                q2 = (ProjVertS16 *)(s->idx[2] << 3);
                q3 = (ProjVertS16 *)(s->idx[3] << 3);
                q2 = (ProjVertS16 *)((u32)q2 + (u32)v);
                q3 = (ProjVertS16 *)((u32)q3 + (u32)v);
                avsz4_cpu(q0, q1, q2, q3, s->otz);
            }

            z = s->otz;
            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            u1 = (u32)ot + (t << 2);
            w1 = getaddr24(u1);
            setaddr24m(u1, (u32)prim << 8);
            setaddr24m(prim, w1);
            *(u32 *)(prim + 0x8) = *(u32 *)&s->sxy[0];
            gte_stsxy_mm(12, prim + 0x20);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            *(u32 *)(prim + 0x4) = D_800EA120_vertWork[(s16)s->idx[0]];
            *(u32 *)(prim + 0xC) = D_800EA120_vertWork[(s16)s->idx[1]];
            *(u32 *)(prim + 0x14) = D_800EA120_vertWork[(s16)s->idx[2]];
            t = D_800EA120_vertWork[(s16)s->idx[3]];
            prim[3] = 8;
            *(u32 *)(prim + 0x1C) = t;
            prim[7] = 0x38;
            prim += 0x24;
            p = (PrimHead *)((u8 *)p + (p->len << 2));
            continue;
        default:
            D_800EC414_gamePrim = prim;
            return;
        }
    }
}

#undef s

// ---- Quad subdivision ----------------------------------------------------

#define s (sp.p)
#define CAVG(a, b) ((((a) & 0xFEFEFEFE) >> 1) + (((b) & 0xFEFEFEFE) >> 1))

u8 *Model_SubdivGT4_8001DB94(u32 *ot, u8 *prim, SubdivQuadGT4 *p, s32 depth) {
    SubdivScratchPtr sp = { (SubdivScratch *)0x1F800000 };
    s32 x0, x1, x2, x3, mn, mx;
    s32 a, b;
    s32 t;
    u32 pk; // function-scope pack temp: global pseudo, so the andi/sll locals swap regs
    u32 *o;
    PolyGT4 *q;
    u32 w0, w1, w2, w3;

    gte_ldsxy3_m(&p->v[0].sxy.w, &p->v[1].sxy.w, &p->v[2].sxy.w);
    gte_stsxy3_nmm(&s->sxy[0], &s->sxy[1], &s->sxy[2]);
    *(u32 *)&s->sxy[3] = p->v[3].sxy.w;
    gte_nclip_b();
    // dead store: any conditional here works (its label gives combine a new label_tick, so the
    // sxy loads below stay lh); needed for the byte match
    if (prim) x0 = 0;
    x0 = s->sxy[0].vx;
    x1 = *(s32 *)&s->sxy[0].vy >> 16;
    if (x1 < x0) {
        x1 = x0;
        x0 = s->sxy[1].vx;
    }

    x2 = s->sxy[2].vx;
    x3 = *(s32 *)&s->sxy[2].vy >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vx;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    // do/while(0) here and below: loop notes shift register allocation (scratch base a3, x0 a2); needed for the byte match
    do {
        if (x0 < mn) mn = x0;
    } while (0);

    if (mx < 0 || mn > 0x180) return prim;
    x0 = s->sxy[0].vy;
    x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
    if (x1 < x0) {
        x1 = x0;

        do {
            x0 = s->sxy[1].vy;
        } while (0);
    }

    x2 = s->sxy[2].vy;
    x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vy;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    if (x0 < mn) mn = x0;
    if (mx < 0 || mn > 0x100) return prim;
    gte_stopz_m(&s->opz);

    if (depth == 0) {
        t = (p->v[0].zz.f.z >> 4) + (p->v[1].zz.f.z >> 4) + (p->v[2].zz.f.z >> 4) + (p->v[3].zz.f.z >> 4);
        if (t < 0x1C) return prim;

        if (t >= 0xFC1) t = 0xFC0;
        o = ot;
        if (!(s->emitFlags & 1)) o = ot + t;
        addp(o, prim);
        q = (PolyGT4 *)prim;
        w3 = p->v[3].sxy.w;
        gte_stsxy3_mm(&q->xy0, &q->xy1, &q->xy2);
        q->xy3 = w3;
        w0 = p->col[0];
        w1 = p->col[1];
        w2 = p->col[2];
        w3 = p->col[3];
        q->rc0.w = w0;
        q->rgb1 = w1;
        q->rgb2 = w2;
        q->rgb3 = w3;
        w0 = p->t0.w;
        w1 = p->t1.w;
        w2 = p->t2.h;
        w3 = p->t3.h;
        q->len = 0xC;
        q->uvc0 = w0;
        q->uvt1 = w1;
        q->uv2 = w2;
        q->uv3 = w3;
        q->rc0.b.code = p->code;
        prim += 0x34;
    } else {
        p[1].v[0].sxy.w = p->v[0].sxy.w;
        p[1].v[0].zz.w = p->v[0].zz.w;
        p[1].col[0] = p->col[0];
        p[1].t0.w = p->t0.w;
        p[1].t1.f.tpage = p->t1.f.tpage;
        a = p->v[0].zz.f.z;
        b = p->v[1].zz.f.z;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0); // reload puts the 0 in a spill reg the ternary inherits
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[1].sxy.d.x;
            gte_ldL11L12((c0 & 0xFFFF) | (c1 << 16));
            c0 = (c1 < c0) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[1].sxy.d.y;
            gte_ldL31L32((d0 & 0xFFFF) | (d1 << 16));
            d0 = (d0 < d1) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[1] = CAVG(p->col[0], p->col[1]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[1].sxy.d.x = (X + d0) / (a + b);
            p[1].v[1].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[1].zz.f.z = (a + b) / 2;
        }

        b = p->v[2].zz.f.z;
        p[1].t1.f.uv.c.v = (p->t0.f.uv.c.v + p->t1.f.uv.c.v) >> 1;
        p[1].t1.f.uv.c.u = (p->t0.f.uv.c.u + p->t1.f.uv.c.u) >> 1;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[2].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[2].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[2] = CAVG(p->col[0], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[2].sxy.d.x = (X + d0) / (a + b);
            p[1].v[2].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[2].zz.f.z = (a + b) / 2;
        }

        a = p->v[1].zz.f.z;
        p[1].t2.uv.c.u = (p->t0.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t2.uv.c.v = (p->t0.f.uv.c.v + p->t2.uv.c.v) >> 1;

        if (a < 0xA4) a = 0xA4;
        {
            s32 X, Y;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            gte_ldL11L12((p->v[1].sxy.d.x & 0xFFFF) | (p->v[2].sxy.d.x << 16));
            gte_ldL31L32((p->v[1].sxy.d.y & 0xFFFF) | (p->v[2].sxy.d.y << 16));
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[3] = CAVG(p->col[1], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[3].sxy.d.x = X / (a + b);
            p[1].v[3].sxy.d.y = Y / (a + b);
            p[1].v[3].zz.f.z = (a + b) / 2;
        }

        p[1].t3.uv.c.u = (p->t1.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t3.uv.c.v = (p->t1.f.uv.c.v + p->t2.uv.c.v) >> 1;
        p[1].code = p->code;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[1].zz.f.z;
        b = p->v[3].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[0].sxy.w = p[1].v[1].sxy.w;
        p[1].v[0].zz.w = p[1].v[1].zz.w;
        p[1].col[0] = p[1].col[1];
        p[1].t0.f.uv.h = p[1].t1.f.uv.h;
        p[1].v[1].sxy.w = p->v[1].sxy.w;
        p[1].v[1].zz.w = p->v[1].zz.w;
        p[1].col[1] = p->col[1];
        p[1].t1.f.uv.h = p->t1.f.uv.h;
        p[1].v[2].sxy.w = p[1].v[3].sxy.w;
        p[1].v[2].zz.w = p[1].v[3].zz.w;
        p[1].col[2] = p[1].col[3];
        p[1].t2.uv.h = p[1].t3.uv.h;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[1].sxy.d.x;
            c1 = p->v[3].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c1 < c0) ? a + b : 0;
            d0 = p->v[1].sxy.d.y;
            d1 = p->v[3].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d0 < d1) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[3] = CAVG(p->col[1], p->col[3]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[3].sxy.d.x = (X + d0) / (a + b);
            p[1].v[3].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[3].zz.f.z = (a + b) / 2;
        }

        p[1].t3.uv.c.u = (p->t1.f.uv.c.u + p->t3.uv.c.u) >> 1;
        p[1].t3.uv.c.v = (p->t1.f.uv.c.v + p->t3.uv.c.v) >> 1;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[2].zz.f.z;
        b = p->v[3].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[0].sxy.w = p[1].v[2].sxy.w;
        p[1].v[0].zz.w = p[1].v[2].zz.w;
        p[1].col[0] = p[1].col[2];
        p[1].t0.f.uv.h = p[1].t2.uv.h;
        p[1].v[1].sxy.w = p[1].v[3].sxy.w;
        p[1].v[1].zz.w = p[1].v[3].zz.w;
        p[1].col[1] = p[1].col[3];
        p[1].t1.f.uv.h = p[1].t3.uv.h;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[2].sxy.d.x;
            c1 = p->v[3].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[2].sxy.d.y;
            d1 = p->v[3].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[2] = CAVG(p->col[2], p->col[3]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[2].sxy.d.x = (X + d0) / (a + b);
            p[1].v[2].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[2].zz.f.z = (a + b) / 2;
        }

        p[1].t2.uv.c.u = (p->t2.uv.c.u + p->t3.uv.c.u) >> 1;
        p[1].t2.uv.c.v = (p->t2.uv.c.v + p->t3.uv.c.v) >> 1;
        p[1].v[3].sxy.w = p->v[3].sxy.w;
        p[1].v[3].zz.w = p->v[3].zz.w;
        p[1].col[3] = p->col[3];
        p[1].t3.h = p->t3.h;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[0].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[1].sxy.w = p[1].v[0].sxy.w;
        p[1].v[1].zz.w = p[1].v[0].zz.w;
        p[1].col[1] = p[1].col[0];
        p[1].t1.f.uv.h = p[1].t0.f.uv.h;
        p[1].v[3].sxy.w = p[1].v[2].sxy.w;
        p[1].v[3].zz.w = p[1].v[2].zz.w;
        p[1].col[3] = p[1].col[2];
        p[1].t3.uv.h = p[1].t2.uv.h;
        p[1].v[2].sxy.w = p->v[2].sxy.w;
        p[1].v[2].zz.w = p->v[2].zz.w;
        p[1].col[2] = p->col[2];
        p[1].t2.uv.h = p->t2.uv.h;

        if (a < 0xA4) a = 0xA4;
        b = p->v[2].zz.f.z;
        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[2].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[2].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[0] = CAVG(p->col[0], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[0].sxy.d.x = (X + d0) / (a + b);
            p[1].v[0].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[0].zz.f.z = (a + b) / 2;
        }

        p[1].t0.f.uv.c.u = (p->t0.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t0.f.uv.c.v = (p->t0.f.uv.c.v + p->t2.uv.c.v) >> 1;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);
    }

    return prim;
}

#undef s
#undef CAVG

#define zw zz.w
#define rgb c.rgb
#define rgbw c.rgbw
#define uv0 t0.f.uv0
#define clut t0.f.clut
#define uvc0 t0.uvc0
#define uv1 t1.f.uv1
#define tpage t1.f.tpage
#define uvt1 t1.uvt1
#define uv2 t2.uv2
#define uv2h t2.uv2h
#define uv3 t3.uv3
#define uv3h t3.uv3h
#define s (sp.p)

u8 *Model_SubdivFT4_8001E848(u32 *ot, u8 *prim, SubdivQuadFT4 *p, s32 depth) {
    SubdivScratchPtr sp = { (SubdivScratch *)0x1F800000 };
    s32 x0, x1, x2, x3, mn, mx;
    s32 a, b;
    s32 t;
    u32 *o;
    PolyFT4Halves *q;
    u32 w1;

    *(u32 *)&s->sxy[0] = p->v[0].sxy.w;
    *(u32 *)&s->sxy[1] = p->v[1].sxy.w;
    *(u32 *)&s->sxy[2] = p->v[2].sxy.w;
    gte_ldsxy3c((u32 *)0x1F8003CC);
    gte_nclip();
    *(u32 *)&s->sxy[3] = p->v[3].sxy.w;
    // dead (flow deletes it), but its label survives until combine
    // and starts a new label_tick: the scratch loads below then narrow to lh;
    // needed for the byte match
    if (prim) x0 = 0;
    x0 = s->sxy[0].vx;
    x1 = *(s32 *)&s->sxy[0].vy >> 16;
    if (x1 < x0) {
        x1 = x0;
        x0 = s->sxy[1].vx;
    }

    x2 = s->sxy[2].vx;
    x3 = *(s32 *)&s->sxy[2].vy >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vx;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    do { // loop note doubles these refs: x0 outranks x1 in global-alloc

        if (x0 < mn) mn = x0;
    } while (0);

    if (mx < 0 || mn > 0x180) return prim;
    x0 = s->sxy[0].vy;
    x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
    if (x1 < x0) {
        x1 = x0;
        x0 = s->sxy[1].vy;
    }

    x2 = s->sxy[2].vy;
    x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vy;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    if (x0 < mn) mn = x0;
    if (mx < 0 || mn > 0x100) return prim;
    gte_stopz(&s->opz);

    if (depth == 0) {
        t = (p->v[0].zz.f.z >> 4) + (p->v[1].zz.f.z >> 4) + (p->v[2].zz.f.z >> 4) + (p->v[3].zz.f.z >> 4);
        if (t >= 0) {
            if (t < 0xFC1) {
                x3 = t;
            } else {
                x3 = 0xFC0;
            }
        } else {
            x3 = 0;
        }

        t = x3;
        o = ot;
        if (!(s->emitFlags & 1)) o = ot + t;
        addp(o, prim);
        q = (PolyFT4Halves *)prim;
        mn = p->v[0].sxy.w;
        w1 = p->v[1].sxy.w;
        q->xy0 = mn;
        q->xy1 = w1;
        mn = p->v[2].sxy.w;
        w1 = p->v[3].sxy.w;
        q->xy2 = mn;
        q->xy3 = w1;
        mn = p->rgbw;
        w1 = p->uvc0;
        q->rc.w = mn;
        q->uvc0_ = w1;
        mn = p->uvt1;
        w1 = p->uv2h;
        q->uvt1_ = mn;
        mn = p->uv3h;
        q->uv2_ = w1;
        q->len = 9;
        q->uv3_ = mn;
        q->rc.b.code = p->code;
        prim += 0x28;
    } else {
    p[1].v[0].sxy.w = p->v[0].sxy.w;
    p[1].v[0].zw = p->v[0].zw;
    p[1].rgb = p->rgb;
    p[1].uvc0 = p->uvc0;
    p[1].tpage = p->tpage;
    a = p->v[0].zz.f.z;
    b = p->v[1].zz.f.z;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[1].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[1].sxy.d.y * b;
        if (p->v[1].sxy.d.x < p->v[0].sxy.d.x) Y += a + b;

        if (p->v[0].sxy.d.y < p->v[1].sxy.d.y) X += a + b;
        p[1].v[1].sxy.d.x = X / (a + b);
        p[1].v[1].sxy.d.y = Y / (a + b);
    }

    p[1].v[1].zz.f.z = (a + b) / 2;
    p[1].uv1.u = (p->uv0.u + p->uv1.u) >> 1;
    p[1].uv1.v = (p->uv0.v + p->uv1.v) >> 1;
    b = p->v[2].zz.f.z;
    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[2].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[2].sxy.d.y * b;
        if (p->v[0].sxy.d.x < p->v[2].sxy.d.x) Y += a + b;

        if (p->v[2].sxy.d.y < p->v[0].sxy.d.y) X += a + b;
        p[1].v[2].sxy.d.x = X / (a + b);
        p[1].v[2].sxy.d.y = Y / (a + b);
    }

    p[1].v[2].zz.f.z = (a + b) / 2;
    p[1].uv2.u = (p->uv0.u + p->uv2.u) >> 1;
    p[1].uv2.v = (p->uv0.v + p->uv2.v) >> 1;
    a = p->v[1].zz.f.z;
    if (a < 0xA4) a = 0xA4;
    p[1].v[3].sxy.d.x = (p->v[1].sxy.d.x * a + p->v[2].sxy.d.x * b) / (a + b);
    p[1].v[3].sxy.d.y = (p->v[1].sxy.d.y * a + p->v[2].sxy.d.y * b) / (a + b);
    p[1].v[3].zz.f.z = (a + b) / 2;
    p[1].uv3.u = (p->uv1.u + p->uv2.u) >> 1;
    p[1].uv3.v = (p->uv1.v + p->uv2.v) >> 1;
    p[1].code = p->code;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[1].zz.f.z;
    b = p->v[3].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[0].sxy.w = p[1].v[1].sxy.w;
    p[1].v[0].zw = p[1].v[1].zw;
    p[1].uv0.u = p[1].uv1.u;
    p[1].uv0.v = p[1].uv1.v;
    p[1].v[1].sxy.w = p->v[1].sxy.w;
    p[1].v[1].zw = p->v[1].zw;
    p[1].uv1.u = p->uv1.u;
    p[1].uv1.v = p->uv1.v;
    p[1].v[2].sxy.w = p[1].v[3].sxy.w;
    p[1].v[2].zw = p[1].v[3].zw;
    p[1].uv2.u = p[1].uv3.u;
    p[1].uv2.v = p[1].uv3.v;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[1].sxy.d.x * a + p->v[3].sxy.d.x * b;
        Y = p->v[1].sxy.d.y * a + p->v[3].sxy.d.y * b;
        if (p->v[3].sxy.d.x < p->v[1].sxy.d.x) Y += a + b;

        if (p->v[1].sxy.d.y < p->v[3].sxy.d.y) X += a + b;
        p[1].v[3].sxy.d.x = X / (a + b);
        p[1].v[3].sxy.d.y = Y / (a + b);
    }

    p[1].v[3].zz.f.z = (a + b) / 2;
    p[1].uv3.u = (p->uv1.u + p->uv3.u) >> 1;
    p[1].uv3.v = (p->uv1.v + p->uv3.v) >> 1;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[2].zz.f.z;
    b = p->v[3].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[0].sxy.w = p[1].v[2].sxy.w;
    p[1].v[0].zw = p[1].v[2].zw;
    p[1].uv0.u = p[1].uv2.u;
    p[1].uv0.v = p[1].uv2.v;
    p[1].v[1].sxy.w = p[1].v[3].sxy.w;
    p[1].v[1].zw = p[1].v[3].zw;
    p[1].uv1.u = p[1].uv3.u;
    p[1].uv1.v = p[1].uv3.v;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[2].sxy.d.x * a + p->v[3].sxy.d.x * b;
        Y = p->v[2].sxy.d.y * a + p->v[3].sxy.d.y * b;
        if (p->v[2].sxy.d.x < p->v[3].sxy.d.x) Y += a + b;

        if (p->v[3].sxy.d.y < p->v[2].sxy.d.y) X += a + b;
        p[1].v[2].sxy.d.x = X / (a + b);
        p[1].v[2].sxy.d.y = Y / (a + b);
    }

    p[1].v[2].zz.f.z = (a + b) / 2;
    p[1].uv2.u = (p->uv2.u + p->uv3.u) >> 1;
    p[1].uv2.v = (p->uv2.v + p->uv3.v) >> 1;
    p[1].v[3].sxy.w = p->v[3].sxy.w;
    p[1].v[3].zw = p->v[3].zw;
    p[1].uv3.u = p->uv3.u;
    p[1].uv3.v = p->uv3.v;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[0].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[1].sxy.w = p[1].v[0].sxy.w;
    p[1].v[1].zw = p[1].v[0].zw;
    p[1].uv1.u = p[1].uv0.u;
    p[1].uv1.v = p[1].uv0.v;
    p[1].v[3].sxy.w = p[1].v[2].sxy.w;
    p[1].v[3].zw = p[1].v[2].zw;
    p[1].uv3.u = p[1].uv2.u;
    p[1].uv3.v = p[1].uv2.v;
    p[1].v[2].sxy.w = p->v[2].sxy.w;
    p[1].v[2].zw = p->v[2].zw;
    p[1].uv2.u = p->uv2.u;
    p[1].uv2.v = p->uv2.v;

    if (a < 0xA4) a = 0xA4;
    b = p->v[2].zz.f.z;
    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[2].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[2].sxy.d.y * b;
        if (p->v[0].sxy.d.x < p->v[2].sxy.d.x) Y += a + b;

        if (p->v[2].sxy.d.y < p->v[0].sxy.d.y) X += a + b;
        p[1].v[0].sxy.d.x = X / (a + b);
        p[1].v[0].sxy.d.y = Y / (a + b);
    }

    p[1].v[0].zz.f.z = (a + b) / 2;
    p[1].uv0.u = (p->uv0.u + p->uv2.u) >> 1;
    p[1].uv0.v = (p->uv0.v + p->uv2.v) >> 1;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);
    }

    return prim;
}

#undef zw
#undef rgb
#undef rgbw
#undef uv0
#undef clut
#undef uvc0
#undef uv1
#undef tpage
#undef uvt1
#undef uv2
#undef uv2h
#undef uv3
#undef uv3h
#undef s
