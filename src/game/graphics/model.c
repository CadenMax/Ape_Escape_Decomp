// model.c: drawing models, first part: copying a face into a packet, projecting room, rigid, turned,
// morphing and skinned models' vertices, the env-map UVs, room model frame stepping and the env-or-lit
// choice, 0x80015F90-0x80016F54, Model_CopyNthFace .. Model_DrawEnvOrLit in address order. The link layout
// shows one original file from Model_CopyNthFace to Model_SubdivFT4 (0x80015F90-0x8001F3BC; nop padding on
// both sides: 2 words after Matrix_Copy, 1 before Ot_SkipEmptyRuns at 0x8001F3C0, no boundary in
// between); it is split in three only because no single setting of this build reproduces all of it:
// RoomModels_Draw and Model_EmitG4 need MASPSX (RoomModels_Draw also the default register count), while
// Model_CopyNthFace and the FT3/GT3/FT4/GT4 emitters need -mhard-float (the loop-invariant hoisting pin)
// with GNU as. The middle is model_mid.c, the rest model_tail.c. This part builds with 2.8.1 -O2 -G0
// -mhard-float and GNU as.
#include "ctx.h"
#include "gte_extra.h"

// gte_ldVXY012 / gte_ldVZ012r (include/gte_extra.h): VXY0-VXY2 written from general registers (with the hazard
// nops between the writes), and VZ0-VZ2 loaded from an SVECTOR[3]
// gte_stsxysz3c (include/gte_extra.h): SXY0/SZ1, SXY1/SZ2, SXY2/SZ3 stored interleaved

//  VXY0-VXY2 written from general registers (with the hazard nops between the
// writes), and VZ0-VZ2 loaded from an SVECTOR[3] -- local, gte_extra.h style
#define gte_ldVXY012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $0;"                              \
        "nop;"                                        \
        "mtc2   %1, $2;"                              \
        "nop;"                                        \
        "mtc2   %2, $4"                               \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#define gte_ldVZ012r( r0 ) __asm__ volatile ( \
        "lwc2   $1, 4( %0 );"                 \
        "lwc2   $3, 12( %0 );"                \
        "lwc2   $5, 20( %0 )"                 \
        :                                     \
        : "r"( r0 ) )
// SXY0/SZ1, SXY1/SZ2, SXY2/SZ3 stored interleaved
#define gte_stsxysz3c( r0 ) __asm__ volatile ( \
        "swc2   $12, 0( %0 );"                 \
        "swc2   $17, 4( %0 );"                 \
        "swc2   $13, 8( %0 );"                 \
        "swc2   $18, 12( %0 );"                \
        "swc2   $14, 16( %0 );"                \
        "swc2   $19, 20( %0 )"                 \
        :                                      \
        : "r"( r0 )                            \
        : "memory" )

// A model header as Model_CopyNthFace_80015F90 reads it: the prim count.
typedef struct {
    u8 pad0[0x16];
    u16 primCount;                      // prims in the list
} FaceModelHdr;

// A prim record of a model's prim list.
typedef struct {
    u8 unk0;
    u8 len;                             // prim length in words
    u8 unk2;
    u8 code;                            // GPU code (0x2C FT4, 0x3C GT4)
    u8 pad4[8];
    s32 uv0;                            // UV word 0 copied to the packet
    s32 uv1;                            // UV word 1 copied to the packet
    u16 uv2;                            // UV word 2 copied to the packet
    u16 uv3;                            // UV word 3 copied to the packet
    u8 ci0;                             // colour index of vertex 0
    u8 ci1;                             // colour index of vertex 1
    u8 ci2;                             // colour index of vertex 2
    u8 ci3;                             // colour index of vertex 3
} ModelPrim;

// A model's words as Model_CopyNthFace_80015F90 reads them.
typedef struct {
    FaceModelHdr *model;                // model header
    s32 *colours;                       // colour words, indexed by the prim's colour indices
    ModelPrim *prims;                   // prim list
} FaceModel;

// The POLY_FT4 words Model_CopyNthFace_80015F90 writes.
typedef struct {
    s32 tag;
    s32 rgb0;                           // POLY_FT4 +4 colour word
    s32 pad8;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 pad20;
    u16 uv3;
} FacePktFT4;

// The POLY_GT4 words Model_CopyNthFace_80015F90 writes.
typedef struct {
    s32 tag;
    s32 rgb0;                           // POLY_GT4 colour word
    s32 pad8;
    s32 uv0;
    s32 rgb1;                           // POLY_GT4 colour word
    s32 pad14;
    s32 uv1;
    s32 rgb2;                           // POLY_GT4 colour word
    s32 pad20;
    u16 uv2;
    u16 pad26;
    s32 rgb3;                           // POLY_GT4 colour word
    s32 pad2C;
    u16 uv3;
} FacePktGT4;

// A room model header as the projection functions read it: the vertex count.
typedef struct {
    u8 pad0[0x12];
    u16 count;
} RoomVertHdr;

// A projected vertex (D_800E7DC0_projVerts): screen xy and depth.
typedef struct {
    s32 xy;
    s32 z;
} ProjVert;

// A room model's words as RoomModel_Project_8001610C reads them.
typedef struct {
    RoomVertHdr *hdr;
    s32 pad4;
    s32 pad8;
    ProjVert *verts;
} RoomVertModel;

// A rigid model header as Model_ProjectRigid_800161E0 reads it: the vertex count.
typedef struct {
    u8 pad0[0x6];
    u16 count;
} RigidVertHdr;

// A rigid model's words as Model_ProjectRigid_800161E0 reads them.
typedef struct {
    RigidVertHdr *hdr;
    s32 pad4;
    s32 pad8;
    ProjVert *verts;
} RigidVertModel;

// A placed room model as RoomModel_ProjectTurned_800162B4 reads it (RoomModel, include/roommodel.h).
typedef struct {
    RoomVertHdr *model;
    u8 pad4[8];
    SVECTOR *v;
    u8 pad10[0xC];
    s32 flags;
} TurnedRoomModel;

// The scratchpad work area of RoomModel_ProjectTurned_800162B4 (0x1F8003C8).
typedef struct {
    s16 x, y, z, pad;
    SVECTOR v[3];
} TurnScratch;

// TurnScratch's address, kept as a pointer or an integer.
typedef union { TurnScratch *p; u32 i; } TurnScratchPtr;

// A morphing room model's header (RoomModel_ProjectMorph_800168E8).
typedef struct {
    u32 flags;
    u16 pad4;
    u16 nkeys;
    u8 pad8[4];
    u16 tblofs;
    u8 padE[4];
    u16 nverts;
} MorphHdr;

// A placed morphing room model as RoomModel_ProjectMorph_800168E8 reads it.
typedef struct {
    MorphHdr *hdr;
    u8 pad4[8];
    SVECTOR *keys;
    u8 pad10[8];
    u16 frame;
} MorphRoomModel;

// The scratchpad work vector of RoomModel_ProjectMorph_800168E8 (0x1F8003C8).
typedef struct {
    SVECTOR base;
    SVECTOR cur;
} MorphScratch;

// A skinned model header as Model_ProjectVerts_80016A80 reads it: the bone (vertex group) count.
typedef struct {
    u8 pad0[0x4];
    u16 count;
} SkinVertHdr;

// A bone's vertex group: count vertices from start.
typedef struct {
    u16 count;
    u16 start;
    u8 pad4[8];
} BoneVertGroup;

// A skinned model's words as Model_ProjectVerts_80016A80 reads them.
typedef struct {
    SkinVertHdr *hdr;
    s32 pad4;
    s32 pad8;
    BoneVertGroup *groups;
    ProjVert *verts;
    MATRIX *mats;
} SkinVertModel;

// A skinned model header as Model_EnvMapUVs_80016BB4 reads it.
typedef struct {
    u8 pad0[4];
    u16 ngroups;
    u16 vofs;
} SkinEnvHdr;

// A skinned model's words as Model_EnvMapUVs_80016BB4 reads them.
typedef struct {
    SkinEnvHdr *hdr;
    s32 pad4;
    s32 pad8;
    BoneVertGroup *groups;
    SVECTOR *verts;
    MATRIX *mats;
} SkinEnvModel;

// An entry of D_800EA120_vertWork as the env-map UV functions write it.
typedef struct {
    u8 pad0[6];
    u16 uv;
} VertWorkUV;

// A rigid model header as Model_EnvMapUVsRigid_80016D80 reads it.
typedef struct {
    u16 unk0;                           // RigidModelHdr.normalOfs (include/gadget.h:105): word offset of the vertCount SVECTORs this function rotates into the UVs
    u16 pad2[2];
    u16 vertCount;                      // vertex count
} RigidNormalHdr;

// A rigid model's words as Model_EnvMapUVsRigid_80016D80 reads them.
typedef struct {
    RigidNormalHdr *hdr;
} RigidNormalModel;

// A room model header as RoomModel_StepFrame_80016E88 reads it: its frame table.
typedef struct FrameTableHdr {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 tblofs;                         // word offset of the frame table (its first u16 is the frame count)
} FrameTableHdr;

// A placed room model as RoomModel_StepFrame_80016E88 reads it (RoomModel, include/roommodel.h).
typedef struct SteppedRoomModel {
    FrameTableHdr *model;               // RoomModel.model (include/roommodel.h:10)
    s32 colors;                         // RoomModel.colors (include/roommodel.h:11)
    s32 prims;                          // RoomModel.prims (include/roommodel.h:12)
    s32 verts;                          // RoomModel.verts (include/roommodel.h:13)
    s32 unk10;
    s32 unk14;
    u16 frame;                          // RoomModel.frame (include/roommodel.h:18)
    u16 animFlags;                      // RoomModel.animFlags (include/roommodel.h:19)
} SteppedRoomModel;

// A model header as Model_DrawEnvOrLit_80016EDC reads it.
typedef struct EnvFlagHdr {
    s8 unk0[0xA];
    u16 unkA;                           // nonzero picks Model_EnvMapUVs + Model_DrawEnvMap, 0 Model_Draw
} EnvFlagHdr;

// A model's words as Model_DrawEnvOrLit_80016EDC passes them on.
typedef struct DrawnModel {
    EnvFlagHdr *model;                  // model header
    s8 unk4[0xC];
} DrawnModel;

extern ProjVert D_800E7DC0_projVerts[];
extern VertWorkUV D_800EA120_vertWork[];

extern int abs(int);
extern void Model_Draw_80017CF4(void *, void *, DrawnModel *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, DrawnModel *);

static inline s32 clamp(s32 t) {
    s32 r;
    s32 c;
    if (t >= 0) { c = t; } else { c = t; }
    if (c >= 0) {
        r = t;
        if (c >= 0x40) r = 0x3F;
    } else {
        r = 0;
    }

    return r;
}

static inline s32 clampRigid(s32 t) {
    s32 r;

    if (t >= 0) {
        if (t < 0x40) r = t;
        else r = 0x3F;
    } else {
        r = 0;
    }

    return r;
}

// ---- Faces ---------------------------------------------------------------

// Finds the n-th prim with code `code` (0x2C FT4 or 0x3C GT4) in the model's prim list and copies its colour words (from obj->colours by the prim's colour indices) and uv words into a GPU packet; returns 1 if found. No callers.
s32 Model_CopyNthFace_80015F90(FaceModel *obj, void *pkt, s32 code, s32 n) {
    s32 k;
    s32 i;
    ModelPrim *p;
    s32 cnt;
    s32 *v;

    k = 0;
    p = obj->prims;
    cnt = obj->model->primCount;
    v = obj->colours;

    for (i = 0; i < cnt; i++) {
        if (p->code == code) {
            if (k == n) {
                switch (code & 0xFC) {
                case 0x2C:
                    ((FacePktFT4 *)pkt)->rgb0 = v[p->ci0];
                    ((FacePktFT4 *)pkt)->uv0 = p->uv0;
                    ((FacePktFT4 *)pkt)->uv1 = p->uv1;
                    ((FacePktFT4 *)pkt)->uv2 = p->uv2;
                    ((FacePktFT4 *)pkt)->uv3 = p->uv3;
                    return 1;
                case 0x3C:
                    ((FacePktGT4 *)pkt)->rgb0 = v[p->ci0];
                    ((FacePktGT4 *)pkt)->rgb1 = v[p->ci1];
                    ((FacePktGT4 *)pkt)->rgb2 = v[p->ci2];
                    ((FacePktGT4 *)pkt)->rgb3 = v[p->ci3];
                    ((FacePktGT4 *)pkt)->uv0 = p->uv0;
                    ((FacePktGT4 *)pkt)->uv1 = p->uv1;
                    ((FacePktGT4 *)pkt)->uv2 = p->uv2;
                    ((FacePktGT4 *)pkt)->uv3 = p->uv3;
                    return 1;
                }

                return 0;
            }

            k++;
        }

        p = (ModelPrim *)((u8 *)p + p->len * 4);
    }

    return 0;
}

// ---- Projection ----------------------------------------------------------

void RoomModel_Project_8001610C(RoomVertModel *model, MATRIX *m, s32 *out) {
    s32 i;
    s32 n;
    ProjVert *v;
    s32 xy0, xy1, xy2;

    i = 0;
    n = model->hdr->count;
    v = model->verts;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    xy0 = v[0].xy;
    xy1 = v[1].xy;
    xy2 = v[2].xy;

    for (; i < n; i += 3) {
        gte_ldVXY012(xy0, xy1, xy2);
        gte_ldVZ012r(&v[i]);
        gte_rtpt();
        xy0 = v[i + 3].xy;
        xy1 = v[i + 4].xy;
        xy2 = v[i + 5].xy;
        gte_stsxysz3c(out);
        out += 6;
    }
}

void Model_ProjectRigid_800161E0(RigidVertModel *mdl, MATRIX *m, s32 *out) {
    s32 i;
    s32 n;
    ProjVert *v;
    s32 xy0, xy1, xy2;

    i = 0;
    v = mdl->verts;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    n = mdl->hdr->count;
    xy0 = v[0].xy;
    xy1 = v[1].xy;
    xy2 = v[2].xy;

    for (; i < n; i += 3) {
        gte_ldVXY012(xy0, xy1, xy2);
        gte_ldVZ012r(&v[i]);
        gte_rtpt();
        xy0 = v[i + 3].xy;
        xy1 = v[i + 4].xy;
        xy2 = v[i + 5].xy;
        gte_stsxysz3c(out);
        out += 6;
    }
}

#define SV1(d, qq) { SVECTOR *q = (qq); d.vx = x + (q)->vz; d.vy = y + (q)->vy; d.vz = z - (q)->vx; }
#define SV2(d, qq) { SVECTOR *q = (qq); d.vx = x - (q)->vx; d.vy = (q)->vy + y; d.vz = z - (q)->vz; }
#define SV3(d, qq) { SVECTOR *q = (qq); d.vx = x - (q)->vz; d.vy = (q)->vy + y; d.vz = (q)->vx + z; }
#define D1(d, q) { s32 a = (q)->vz, b = (q)->vy, c = (q)->vx; d.vx = x + a; d.vy = y + b; d.vz = z - c; }
#define D1A(d, q) { s32 a, b, c; ld_svzyx_m(q, a, b, c); d.vx = x + a; d.vy = y + b; d.vz = z - c; }
#define D2(d, q) d.vx = x - (q)->vx; d.vy = (q)->vy + y; d.vz = z - (q)->vz;
#define D3(d, q) d.vx = x - (q)->vz; d.vy = (q)->vy + y; d.vz = (q)->vx + z;
#define STORE(o) gte_stsxy3sz3_s8(o);
#define EP(d, qq, wofs) { w = *(s32 *)(wofs); vz = (qq)->vz; hi = w >> 16; w = (w << 16) >> 16; d.vx = x + w; d.vy = y + hi; d.vz = z + vz; }
#define EL(d, qq, wofs) { w2 = *(s32 *)(wofs); vz2 = (qq)->vz; hi2 = w2 >> 16; w2 = (w2 << 16) >> 16; w2 += x; d.vx = w2; w2 = hi2 + y; d.vy = w2; w2 = vz2 + z; d.vz = w2; }
#define s (sp.p)

void RoomModel_ProjectTurned_800162B4(TurnedRoomModel *o, ProjVert *out) {
    TurnScratchPtr sp = { (TurnScratch *)0x1F8003C8 };
    SVECTOR *p;
    SVECTOR *q;
    SVECTOR *pp;
    s32 n;
    s32 x, y, z;
    s32 i;
    s32 w, hi, vz;
    s32 w2, hi2, vz2;

    p = o->v;
    n = o->model->count;
    // dead store: the extra definition of x makes GCC load s->x..z as lhu + sign-extend
    // and changes the scheduling; needed for the byte match
    if (p) x = 0;
    x = s->x;
    y = s->y;
    z = s->z;
    // empty do/while(0): scheduling barrier that keeps the o->flags load after the x/y/z loads; needed for the byte match
    do {} while (0);

    switch ((o->flags >> 10) & 3) {
    case 1:
        D1(s->v[0], &p[0]);
        D1(s->v[1], &p[1]);
        D1A(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV1(s->v[0], p + 3);
            SV1(s->v[1], p + 4);
            SV1(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    case 2:
        D2(s->v[0], &p[0]);
        D2(s->v[1], &p[1]);
        D2(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV2(s->v[0], p + 3);
            SV2(s->v[1], p + 4);
            SV2(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    case 3:
        D3(s->v[0], &p[0]);
        D3(s->v[1], &p[1]);
        D3(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV3(s->v[0], p + 3);
            SV3(s->v[1], p + 4);
            SV3(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    default:
        i = 0;
        EP(s->v[0], &p[0], &p[0].vx);
        EP(s->v[1], &p[1], &p[1].vx);
        EP(s->v[2], &p[2], &p[2].vx);

        for (; i < n; i += 3) {
            gte_ldv3c(&s->v[0]);
            gte_rtpt();
            EL(s->v[0], &p[i + 3], &p[i + 3].vx);
            EL(s->v[1], &p[i + 4], &p[i + 4].vx);
            EL(s->v[2], &p[i + 5], &p[i + 5].vx);
            STORE(out);
            out += 3;
        }
        break;
    }
}

#undef SV1
#undef SV2
#undef SV3
#undef D1
#undef D1A
#undef D2
#undef D3
#undef STORE
#undef EP
#undef EL
#undef s

void RoomModel_ProjectMorph_800168E8(MorphRoomModel *a, s32 *out) {
    MorphScratch *s = (MorphScratch *)0x1F8003C8;
    MorphHdr *h;
    s32 n;
    u32 frame;
    u16 key;
    SVECTOR *p0;
    SVECTOR *p1;
    s32 i;
    s32 x, y, d;

    h = a->hdr;
    n = h->nverts;

    if (h->flags & 0x2000) {
        frame = a->frame;
        key = frame >> 12;
        p0 = &a->keys[key * n];

        if (key == h->nkeys - 1) {
            p1 = a->keys;
        } else {
            p1 = p0 + n;
        }
    } else {
        { u16 *tbl = (u16 *)((u32 *)h + h->tblofs); frame = tbl[a->frame + 1]; }
        key = frame >> 12;
        p0 = &a->keys[key * n];

        if (key == h->nkeys - 1) {
            p1 = a->keys;
        } else {
            p1 = p0 + n;
        }
    }

    frame &= 0xFFF;

    for (i = 0; i < n; i++) {
        x = p0[i].vx;
        y = p1[i].vx;
        gte_lddp(frame);
        d = y - x;
        s->cur.vx = s->base.vx + x;
        gte_ldir1(d);
        x = p0[i].vy;
        y = p1[i].vy;
        d = y - x;
        s->cur.vy = s->base.vy + x;
        gte_ldir2(d);
        x = p0[i].vz;
        y = p1[i].vz;
        d = y - x;
        s->cur.vz = s->base.vz + x;
        gte_ldir3(d);
        gte_gpf12();
        gte_stmacv(x, y, d);
        s->cur.vx += x;
        s->cur.vy += y;
        s->cur.vz += d;
        gte_ldv0(&s->cur);
        gte_rtps();
        gte_stsxy(out);
        gte_stsz(out + 1);
        out += 2;
    }
}

// Projects the model's vertices to the screen with the GTE (RTPT), one bone
// group at a time with that bone's matrix, into D_800E7DC0_projVerts.
void Model_ProjectVerts_80016A80(SkinVertModel *mdl) {
    s32 i;
    s32 j;
    s32 n;
    s32 end;
    ProjVert *v;
    MATRIX *mats;
    BoneVertGroup *g;
    ProjVert *out;
    s32 xy0;
    s32 xy1;
    s32 xy2;

    out = D_800E7DC0_projVerts;
    mats = mdl->mats;
    v = mdl->verts;
    n = mdl->hdr->count;
    g = mdl->groups;

    for (j = 0; j < n; j++) {
        gte_SetRotMatrix(&mats[j + 1]);
        gte_SetTransMatrix(&mats[j + 1]);
        i = g[j].start;
        end = i + g[j].count;
        xy0 = v[i].xy;
        xy1 = v[i + 1].xy;
        xy2 = v[i + 2].xy;

        for (; i < end; i += 3) {
            gte_ldVXY012(xy0, xy1, xy2);
            gte_ldVZ012r(&v[i]);
            gte_rtpt();
            xy0 = v[i + 3].xy;
            xy1 = v[i + 4].xy;
            xy2 = v[i + 5].xy;
            //  three identical arms on ONE line (line notes would stop jump2
            // merging them); they raise the out pointer's alloc priority
            if (xy1 != 0) { gte_stsxysz3c(&out[i]); } else if (xy2 != 0) { gte_stsxysz3c(&out[i]); } else { gte_stsxysz3c(&out[i]); }
        }
    }
}

// ---- Env-map UVs ---------------------------------------------------------

void Model_EnvMapUVs_80016BB4(SkinEnvModel *mdl) {
    VertWorkUV *out;
    SVECTOR *v;
    MATRIX *mats;
    s32 i, j, k, end;
    s32 x, y, z;
    s32 u, w, t;
    s32 q;

    out = D_800EA120_vertWork;
    v = &mdl->verts[mdl->hdr->vofs];
    mats = mdl->mats;

    for (j = 0; j < mdl->hdr->ngroups; j++) {
        gte_SetRotMatrix(&mats[j + 1]);
        gte_SetTransMatrix(&mats[j + 1]);
        k = mdl->groups[j].start;
        end = k + mdl->groups[j].count;
        for (i = k; i < end; i++) {
            gte_ldv0(&v[i]);
            gte_rtv0();
            gte_ReadMac3(z);
            gte_ReadMac2(y);
            gte_ReadMac1(x);
            z = abs(z);
            t = ((z * -(y * 40)) >> 24) + 31;
            q = clamp(t);
            t = x * 40;
            w = ((z * t) >> 24) + 31;
            { s32 r, c;

            if (w >= 0) { c = w; } else { c = w; }
            u = q;

            if (c >= 0) { r = w; if (c >= 0x40) r = 0x3F; } else { r = 0; }
            w = r; }
            out[i].uv = w | (u << 8);
        }
    }
}

void Model_EnvMapUVsRigid_80016D80(RigidNormalModel *mdl) {
    SVECTOR *v;
    VertWorkUV *out;
    s32 i;
    s32 x, y, z;
    s32 u, w, t;

    i = 0;
    out = D_800EA120_vertWork;
    v = (SVECTOR *)((u32 *)mdl->hdr + mdl->hdr->unk0);

    for (; i < mdl->hdr->vertCount; i++) {
        gte_ldv0(&v[i]);
        gte_rtv0();
        gte_ReadMac3(z);
        gte_ReadMac2(y);
        gte_ReadMac1(x);
        z = abs(z);
        u = ((z * -(y * 40)) >> 24) + 31;
        u = clampRigid(u);
        t = x * 40;
        t = ((z * t) >> 24) + 31;
        w = clampRigid(t);
        out[i].uv = (u << 8) | w;
    }
}

// ---- Frames and the draw choice ------------------------------------------

void RoomModel_StepFrame_80016E88(SteppedRoomModel *rm) {
    FrameTableHdr *inner;
    u16 *ptr;
    u16 frame;
    u16 flags;
    u32 next;

    inner = rm->model;
    frame = rm->frame;
    flags = rm->animFlags;
    ptr = (u16 *)((u8 *)inner + inner->tblofs * 4);
    next = frame + 1;

    if (!(flags & 1)) {
        if (*ptr < next) {
            next = 1;

            if (flags & 2) {
                next = frame;
            }
        }

        rm->frame = next;
    }
}

void Model_DrawEnvOrLit_80016EDC(void *ot, void *verts, DrawnModel *mdl) {
    if (mdl->model->unkA != 0) {
        Model_EnvMapUVs_80016BB4((SkinEnvModel *)mdl);
        Model_DrawEnvMap_8001CE74(ot, verts, mdl);
    } else {
        Model_Draw_80017CF4(ot, verts, mdl);
    }
}
