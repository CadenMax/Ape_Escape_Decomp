#include "ctx.h"

typedef struct Unk80139F08 {
    s32 model;                          // model header (Model_Bind_80015AE0)
    s32 colours;                        // CVECTOR colours, header + 0xC
    s32 prims;                          // polygon list (Model_Bind_80015AE0)
    s32 bones;                          // bone records (Model_Bind_80015AE0)
    s32 verts;                          // vertex array (Model_Bind_80015AE0)
    s32 boneMats;                       // bone matrices (Model_Bind_80015AE0)
    s32 srcColours;                     // DpqColor input colours (Cutscene_CmdDepthCueObject: DpqColor(unk18 -> unk4)); Cutscene_BindModel/BindRoomModel point it at the same colours as unk4, and Cutscene_LoadObjects gives flag-0x10 copies (CutObjEntry.flags bit 4) a private copy
} Unk80139F08;

extern void Model_Bind_80015AE0(void);

void Cutscene_BindModel_80139F08(Unk80139F08 *obj, s32 model) {
    s32 data;

    Model_Bind_80015AE0();
    data = model + 0xC;
    obj->colours = data;
    obj->srcColours = data;
}
