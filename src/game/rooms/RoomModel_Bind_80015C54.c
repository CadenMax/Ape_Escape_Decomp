#include "ctx.h"

typedef struct {
    u32 flags;
    u8 pad4[0xC];
    u16 vertsOfs;                       // word offset of the vertex array from the header
    u8 pad12[2];
    u16 primsOfs;                       // word offset of the primitive list from the header
} Hdr;

typedef struct {
    Hdr *model;                         // RoomModel.model (include/roommodel.h:10)
    void *colors;                       // RoomModel.colors (include/roommodel.h:11)
    void *prims;                        // RoomModel.prims (include/roommodel.h:12)
    void *verts;                        // RoomModel.verts (include/roommodel.h:13)
    u8 pad10[8];
    s16 frame;                          // RoomModel.frame (include/roommodel.h:18)
    u16 animFlags;                      // RoomModel.animFlags (include/roommodel.h:19)
} Obj;

void RoomModel_Bind_80015C54(Obj *rm, Hdr *hdr) {
    u32 f;

    rm->model = hdr;
    f = rm->model->flags;
    if (!(f & 0xF0)) {
        rm->colors = (u8 *)rm->model + 0x18;
        rm->verts = (u32 *)rm->model + rm->model->vertsOfs;
        rm->prims = (u32 *)rm->model + rm->model->primsOfs;

        if (f & 0x300000) {
            rm->frame = 0;
            rm->animFlags = 0;

            if (f & 0x4000) {
                rm->animFlags = 1;
            }

            if (f & 0x8000) {
                rm->animFlags |= 2;
            }
        }
    }
}
