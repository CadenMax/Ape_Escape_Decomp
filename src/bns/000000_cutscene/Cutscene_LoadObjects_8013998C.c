#include "ctx.h"
#include "cutscene.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    u16 unkE;
    s16 unk10;
    u16 unk12;
    s16 unk14;
    u16 unk16;
} Sub;

typedef struct {
    Sub *unk0;
    u8 *unk4;
    u8 *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 *unk18;
} Obj;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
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
extern void func_800A3840(void *, void *, s32);
extern s32 Cutscene_SetPrimFlags_8013B940(void *, s32, PrimSet *);
extern void Cutscene_AllocObjectFlags_80139F8C(s32);

void Cutscene_LoadObjects_8013998C(u32 *data) {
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
            v = D_8013C5D4_objects[i]->unk0->unk12;
            if (D_8013C5DC_maxVertCount < v) {
                D_8013C5DC_maxVertCount = v;
            }
            v = D_8013C5D4_objects[i]->unk0->unkE;
            if (D_8013C5E0_maxColourCount < v) {
                D_8013C5E0_maxColourCount = v;
            }
            break;
        case 3:
            Cutscene_BindModel_80139F08(o, data + (*(u32 *)e & 0xFFFFFF));
            o++;
            v = D_8013C5D4_objects[i]->unk0->unk6;
            if (D_8013C5DC_maxVertCount < v) {
                D_8013C5DC_maxVertCount = v;
            }
            v = D_8013C5D4_objects[i]->unk0->unk8;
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
                Cutscene_BindRoomModel_80139EC4(o, src->unk0);
                a = src->unk4;
                b = src->unk8;
                c = src->unk0->unkE;
                o++;
                size = src->unk0->unk16;
                D_8013C5D4_objects[i]->unk8 = buf;
                m = Cutscene_PrimListSpan_80139FEC(b, size);
                d = buf;
                break;
            case 3:
                src = D_8013C5D4_objects[e->ref];
                Cutscene_BindModel_80139F08(o, src->unk0);
                a = src->unk4;
                b = src->unk8;
                c = src->unk0->unk8;
                o++;
                m = src->unk0->unk2;
                D_8013C5D4_objects[i]->unk8 = buf;
                size = Cutscene_PrimListSize_80139FB8(b, m);
                d = buf;
                break;
            }
            len = size * 4;
            func_800A3840(d, b, len);
            buf += len;
            if (f->flags & 1) {
                ps.unk3 = 3;
                ps.unk0 = 1;
                ps.unk2 = (f->flags >> 1) & 3;
                Cutscene_SetPrimFlags_8013B940(d, m, &ps);
            }
            if (f->flags & 8) {
                ps.unk3 = 4;
                ps.unk1 = 0;
                Cutscene_SetPrimFlags_8013B940(d, m, &ps);
            }
            if (f->flags & 0x10) {
                f = (CutObjEntry *)D_8013C5D4_objects[i];
                ((Obj *)f)->unk4 = buf;
                func_800A3840(buf, a, c * 4);
                buf += c * 4;
                ((Obj *)f)->unk18 = buf;
                func_800A3840(buf, a, c * 4);
                buf += c * 4;
            }
            break;
        }
        }
    }
    Cutscene_AllocObjectFlags_80139F8C(D_8013C5D8_objectCount);
}
