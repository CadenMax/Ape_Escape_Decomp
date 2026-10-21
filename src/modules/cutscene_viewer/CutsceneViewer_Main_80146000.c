#include "ctx.h"

extern s32 D_80146770_state;
extern s32 CutsceneViewer_Menu_8014607C(void);
extern void CutsceneViewer_Play_80146500(void);

// In-stage cutscene viewer menu: 12 entries of {room, scene, load list} (CutsceneViewer_Play_80146500). No game mode is known to load this module.
s32 CutsceneViewer_Main_80146000(void) {
    D_80146770_state = 0;

    while (1) {
        switch (D_80146770_state) {
        case 0:
            if (CutsceneViewer_Menu_8014607C() < 0) {
                return 0;
            }
            break;
        case 1:
            CutsceneViewer_Play_80146500();
            break;
        }
    }
}
