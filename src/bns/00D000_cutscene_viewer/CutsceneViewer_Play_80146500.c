#include "ctx.h"
#include "game.h"

typedef struct {
    s32 room;                           // room id for Room_Enter_80031B80
    s32 scene;                          // in-stage cutscene id for the setter Cutscene_Request_8009B890
    s32 loadList;                       // file list for Load_StartList_80011194
} Entry;

extern Entry D_80146878_entries[];
extern s32 D_80146774_cursor;
extern s32 D_80146770_state;
extern Game D_800EC410_game;

extern void Load_StartList_80011194(s32);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void Gfx_ResetScreen_8005BF10(void);
extern void Room_Enter_80031B80(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern void Pad_Update_80013254(s32);
extern void Cutscene_UpdateInGame_8009B8DC(void);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void func_800286EC(s32);
extern void Gfx_QueueFlip_8005DF10(void *, void *, s32, void *);

s32 CutsceneViewer_Play_80146500(void) {
    s32 t;
    u8 *p1;
    u8 *p2;
    u8 *p3;

    Load_StartList_80011194(D_80146878_entries[D_80146774_cursor].loadList);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
    }
    Gfx_ResetScreen_8005BF10();
    Room_Enter_80031B80(D_80146878_entries[D_80146774_cursor].room, 0);
    Cutscene_Request_8009B890(D_80146878_entries[D_80146774_cursor].scene);
    while (1) {
        Pad_Update_80013254(1);
        Cutscene_UpdateInGame_8009B8DC();
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        if (Cutscene_IsActive_8009B880() == 0) {
            break;
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        t = D_800EC410_game.bufIdx * 0x4078;
        p1 = (u8 *)&D_800EC410_game + 0x10;
        p2 = (u8 *)&D_800EC410_game + 0x6C;
        p3 = (u8 *)&D_800EC410_game + 0x4080;
        Gfx_QueueFlip_8005DF10(t + p1, t + p2, (s32)D_800EC410_game.ot + 0x3FFC, t + p3);
    }
    D_80146770_state = 0;
    return 0;
}
