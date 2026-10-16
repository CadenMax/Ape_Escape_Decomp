#include "ctx.h"
#include "game.h"

extern CutsceneReq D_800F5B60_cutsceneReq;

// Requests in-stage cutscene `scene`: D_800F5B60_cutsceneReq.state = 1 (loading / fading in), .scene = scene. Callers
// pass cutscene ids: stage mechanisms in the bns overlays (ids 0-9, 0xB, 0xC) and the cutscene viewer's selected entry.
void Cutscene_Request_8009B890(u8 scene) {
    D_800F5B60_cutsceneReq.state = 1;
    D_800F5B60_cutsceneReq.scene = scene;
}
