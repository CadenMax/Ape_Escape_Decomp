#include "ctx.h"
#include "cutscene.h"

typedef struct {
    s16 unk0;
    u16 primCount;                      // boned header: number of prims in the polygon list
    s16 unk4;
    u16 vertCount;                      // boned header vertex count
    u16 colourCount;                    // boned header colour count (room headers get it from roomColourCount)
    s16 unkA;
    s16 unkC;
    u16 roomColourCount;                // room-model header colour count
    s16 unk10;
    u16 roomVertCount;                  // room-model header vertex count
    s16 unk14;
    u16 roomPrimWords;                  // room-model header: polygon list length in words
} Sub;

typedef struct {
    Sub *model;                         // model header
    u8 *colours;                        // CVECTOR colours
    u8 *prims;                          // polygon list
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 *srcColours;                     // DpqColor input colours (Cutscene_CmdDepthCueObject: DpqColor(srcColours -> colours)); Cutscene_BindModel/BindRoomModel set it equal to colours, and Cutscene_BindObjects gives flag-0x10 copies (CutObjEntry.flags bit 4) private colours and srcColours buffers
} Obj;

typedef struct {
    u8 semiTrans;                       // value for GPU code bit 1 (setSemiTrans)
    u8 shadeTex;                        // value for GPU code bit 0 (setShadeTex)
    u8 abr;                             // semi-transparency rate: tpage bits 5-6 (and prim byte 2 bits 3-4)
    u8 mask;                            // which fields to set: 1 = semiTrans, 2 = abr, 4 = shadeTex
} PrimSet;

extern CutObjEntry *D_8013C5D0_objectEntries;
extern Obj **D_8013C5D4_objects;
extern u32 D_8013C5D8_objectCount;
extern u32 D_8013C5DC_maxVertCount;
extern u32 D_8013C5E0_maxColourCount;

extern Obj **Mem_Smalloc_8008C17C(s32);
extern void Cutscene_BindRoomModel_80139EC4(Obj *, void *);
extern void Cutscene_BindModel_80139F08(Obj *, void *);
extern s32 Cutscene_PrimListSpan_80139FEC(u8 *, s32);
extern s32 Cutscene_PrimListSize_80139FB8(u8 *, s32);
extern void memcpy(void *, void *, s32);
extern s32 Cutscene_SetPrimFlags_8013B940(void *, s32, PrimSet *);
extern void Cutscene_AllocObjectFlags_80139F8C(s32);

void Cutscene_BindObjects_8013998C(u32 *data) {
    PrimSet ps;
    u8 *buf;
    CutObjEntry *e;
    u32 n;
    u32 i;
    s32 size;
    Obj *o;
    Obj *src;
    Obj ***pp;
    Obj *dst;
    s32 m;
    s32 len;
    u32 v;

    n = *data;
    buf = (u8 *)0x80193800;
    e = (CutObjEntry *)(data + 1);
    size = 0;
    D_8013C5D0_objectEntries = e;
    D_8013C5D8_objectCount = n;
    for (i = 0; i < D_8013C5D8_objectCount; i++) {
        switch (e[i].type & 0xF) {
        case 2:
            size += 0x1C;
            break;
        case 3:
        case 4:
            size += 0x1C;
            break;
        }
    }

    pp = &D_8013C5D4_objects;
    *pp = Mem_Smalloc_8008C17C(D_8013C5D8_objectCount * 4 + size);
    o = (Obj *)(D_8013C5D4_objects + D_8013C5D8_objectCount);

    for (i = 0; i < D_8013C5D8_objectCount; i++, e++) {
        D_8013C5D4_objects[i] = o;

        switch (e->type) {
        case 2:
            Cutscene_BindRoomModel_80139EC4(o, data + (*(u32 *)e & 0xFFFFFF));
            o++;
            v = D_8013C5D4_objects[i]->model->roomVertCount;
            if (D_8013C5DC_maxVertCount < v) {
                D_8013C5DC_maxVertCount = v;
            }

            v = D_8013C5D4_objects[i]->model->roomColourCount;
            if (D_8013C5E0_maxColourCount < v) {
                D_8013C5E0_maxColourCount = v;
            }
            break;
        case 3:
            Cutscene_BindModel_80139F08(o, data + (*(u32 *)e & 0xFFFFFF));
            o++;
            v = D_8013C5D4_objects[i]->model->vertCount;
            if (D_8013C5DC_maxVertCount < v) {
                D_8013C5DC_maxVertCount = v;
            }

            v = D_8013C5D4_objects[i]->model->colourCount;
            if (D_8013C5E0_maxColourCount < v) {
                D_8013C5E0_maxColourCount = v;
            }
            break;
        case 4: {
            CutObjEntry *f = e;
            s32 c;
            u8 *b;
            u8 *d;
            u8 *a;

            switch (D_8013C5D0_objectEntries[e->ref].type) {
            case 2:
                src = D_8013C5D4_objects[e->ref];
                Cutscene_BindRoomModel_80139EC4(o, src->model);
                a = src->colours;
                b = src->prims;
                c = src->model->roomColourCount;
                o++;
                size = src->model->roomPrimWords;
                D_8013C5D4_objects[i]->prims = buf;
                m = Cutscene_PrimListSpan_80139FEC(b, size);
                d = buf;
                break;
            case 3:
                src = D_8013C5D4_objects[e->ref];
                Cutscene_BindModel_80139F08(o, src->model);
                a = src->colours;
                b = src->prims;
                c = src->model->colourCount;
                o++;
                m = src->model->primCount;
                D_8013C5D4_objects[i]->prims = buf;
                size = Cutscene_PrimListSize_80139FB8(b, m);
                d = buf;
                break;
            }

            len = size * 4;
            memcpy(d, b, len);
            buf += len;

            if (f->flags & 1) {
                ps.mask = 3;
                ps.semiTrans = 1;
                ps.abr = (f->flags >> 1) & 3;
                Cutscene_SetPrimFlags_8013B940(d, m, &ps);
            }

            if (f->flags & 8) {
                ps.mask = 4;
                ps.shadeTex = 0;
                Cutscene_SetPrimFlags_8013B940(d, m, &ps);
            }

            if (f->flags & 0x10) {
                f = (CutObjEntry *)D_8013C5D4_objects[i];
                ((Obj *)f)->colours = buf;
                memcpy(buf, a, c * 4);
                buf += c * 4;
                ((Obj *)f)->srcColours = buf;
                memcpy(buf, a, c * 4);
                buf += c * 4;
            }
            break;
        }
        }
    }

    Cutscene_AllocObjectFlags_80139F8C(D_8013C5D8_objectCount);
}
