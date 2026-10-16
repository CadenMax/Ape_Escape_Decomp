#include "ctx.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 colourCount;                    // the colour count Cutscene_DrawModel reads; set from roomColourCount
    s16 unkA;
    s16 unkC;
    u16 roomColourCount;                // room-model header colour count
} Sub;

typedef struct Obj {
    Sub *model;                         // model header (RoomModel.model)
    s32 colours;                        // vertex colours, header + 0x18 (RoomModel.colors)
    s32 prims;                          // primitive list (RoomModel.prims)
    s32 verts;                          // vertex array (RoomModel.verts)
    s32 unk10;
    s32 unk14;
    s32 srcColours;                     // DpqColor input colours (Cutscene_CmdDepthCueObject: DpqColor(srcColours -> colours)); Cutscene_BindModel/BindRoomModel set it equal to colours, and Cutscene_BindObjects gives flag-0x10 copies (CutObjEntry.flags bit 4) private colours and srcColours buffers (overwrites RoomModel.frame/animFlags)
} Obj;

extern void RoomModel_Bind_80015C54(Obj *);

void Cutscene_BindRoomModel_80139EC4(Obj *obj) {
    Sub *sub;

    RoomModel_Bind_80015C54(obj);
    sub = obj->model;
    sub->colourCount = sub->roomColourCount;
    obj->srcColours = obj->colours;
}
