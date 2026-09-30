#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x7E];
    u8 unk7E;
    u8 unk7F;
} Entity;

extern s32 ZakoAI_Type67_FindTwin_8013FB38(Entity *arg0, s32 arg1, s32 arg2);

s32 ZakoAI_Type67_ParentAlive_8013FBD4(Entity *arg0) {
    if (arg0->unk7E == 0x68) {
        return ZakoAI_Type67_FindTwin_8013FB38(arg0, 0x67, 1);
    }
    return 0;
}
