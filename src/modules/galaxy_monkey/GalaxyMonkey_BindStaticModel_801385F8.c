#include "ctx.h"
typedef struct { u8 pad[0x10]; u16 vertsOfs; u16 pad12; u16 primsOfs; u16 pad16; } Hdr; // vertsOfs / primsOfs: word offsets of the vertex array and the primitive list from the header
typedef struct { Hdr *model; Hdr *colors; u32 *prims; u32 *verts; } Out; // same layout as the first 0x10 bytes of RoomModel (include/roommodel.h:10-13)
void GalaxyMonkey_BindStaticModel_801385F8(Out *out, Hdr *h) {
    out->model = h;
    out->colors = h + 1;
    out->verts = (u32 *)out->model + out->model->vertsOfs;
    out->prims = (u32 *)out->model + out->model->primsOfs;
}
