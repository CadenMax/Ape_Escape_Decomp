#ifndef CUTSCENE_H
#define CUTSCENE_H

// The story-cutscene overlay (bns 000000) and its overlay-local globals.
// Evidence: docs/cutscenes.md.

#include "libcd.h" // CdlLOC (strPos)

// A scene's flag word, read both whole and as bits (Cutscene_InitDisplay_80136C2C only matches with
// the bitfields: it compares the letterbox bit with 1).
typedef union SceneFlags {
    u32 w;
    struct {
        u32 doubleSpeed : 1; // bit 0: CdlModeSpeed, CD mode 0x1A0 instead of 0x120
        u32 xa : 1;         // bit 1: XA audio (mode |= 0x48, Cutscene_SetXAChannel(1))
        u32 isbg : 1;       // bit 2: the draw env's isbg
        u32 letterbox : 1;  // bit 3: the clip loses 0x1E top and bottom, and Cutscene_FadeInBars runs
        u32 rest : 28;
    } b;
} SceneFlags;

// The 0xC bytes a scene copies from its .ALL file header (+0x18 there, +0xC in the scene entry;
// Cutscene_LoadSceneFiles_80136898 copies them as one struct).
typedef struct SceneHdr {
    s32 unk0;               // 0x00 no reader in retail (Cutscene_LoadSceneFiles_80136898 only copies it with the
                            //      header). The prototype read its low halfword as the scene's frame rate: its
                            //      copy of Cutscene_SetupScene set the VSync rate to 60 / value (0 when that is 1),
                            //      where retail reads Scene.vsyncRate
    SceneFlags flags;       // 0x04 see SceneFlags
    u32 endFrame;           // 0x08 Cutscene_PlayScene ends the scene at this frame; 0 = none
} SceneHdr;

// One mode-0x1A story scene: D_8013C100_scenes[9], 0x1C bytes each. Cutscene_SetupScene_80136684
// points D_8013C4F4_scene at the entry being played.
typedef struct Scene {
    u8 vsyncRate;           // 0x00 copied to D_8013C520_sceneVSyncRate
    u8 ringSectors;         // 0x01 stream ring-buffer sectors (Cutscene_StreamInit)
    u8 unk2;                // 0x02 no access in retail. The prototype's scene entries are 0x18 bytes and start at
                            //      allName, so vsyncRate .. fadeType (0x00-0x03) were added after it
    u8 fadeType;            // 0x03 Cutscene_FadeOut: 2/3/6 fade to white, 1/4/5 to black, 0/7/8 cut
    char *allName;          // 0x04 "\DEMO\<name>.ALL;1" (CdSearchFile in Cutscene_LoadSceneFiles)
    char *strName;          // 0x08 "\DEMO\<name>.STR;1"
    SceneHdr hdr;           // 0x0C copied from the .ALL header
    CdlLOC strPos;          // 0x18 position of the .STR file (Cutscene_LoadSceneFiles), where the stream starts
} Scene;

// One entry of the scene's object table (Cutscene_BindObjects_8013998C); D_8013C5D0_objectEntries
// points at the first. The low 24 bits of the whole word are the object's data offset in words.
typedef struct CutObjEntry {
    u16 flags;              // 0x00 CUTOBJ_COPY_* (bits 1-2: the semi-transparency rate for CUTOBJ_COPY_SEMI_TRANS)
    u8 ref;                 // 0x02 type 4: the object it copies
    u8 type;                // 0x03 2 = room-format model, 3 = boned model, 4 = copy of object ref (Cutscene_GetObjectType)
} CutObjEntry;

// CutObjEntry.flags, from the code only (not seen at work): read only for a type-4 entry (a copy of object ref), by
// Cutscene_BindObjects_8013998C after it copies the source's primitive list. SEMI_TRANS makes every copied prim
// semi-transparent at the rate in bits 1-2 (GPU code bit 1, and the rate into the prim's byte 2 and, for a
// textured prim, its tpage); TEX_SHADED clears every copied prim's raw-texture bit (setShadeTex 0: its texture is
// lit by the prim's colour); OWN_COLOURS gives the copy its own two colour buffers (colours and the depth-cue source
// srcColours), each a copy of the source's colours (through Cutscene_SetPrimFlags_8013B940 for the first two).
#define CUTOBJ_COPY_SEMI_TRANS 0x1
#define CUTOBJ_COPY_TEX_SHADED 0x8
#define CUTOBJ_COPY_OWN_COLOURS 0x10

// The head of a command packet in a scene's command list: Cutscene_Play* runs each through
// D_8013C21C_cmdHandlers[cmd] with the data after the head, then steps to the next packet by len halfwords.
typedef struct CutCmdHead {
    u16 len;                // 0x00 packet length in halfwords; 0 ends the list
    u8 cmd;                 // 0x02 command number, index into D_8013C21C_cmdHandlers
    u8 unk3;                // 0x03 per command; the draw commands (Cutscene_CmdDraw*) pass it to Cutscene_GetObject_80139950 as the object index
} CutCmdHead;

// The last model-drawing command: D_8013C5C0_lastDrawCmd. Each draw command stores a handler (itself,
// or Cutscene_CmdDrawBonedScaled for commands 31/32) and its packet data here; no reader was found.
typedef struct CutDrawCmd {
    void *handler;          // 0x00 the command handler (Cutscene_CmdDrawObject*, Cutscene_CmdDrawBoned*)
    void *args;             // 0x04 its packet data
} CutDrawCmd;

// The draw parameters the draw commands pass to Cutscene_DrawModel_8013BA20: D_8013C5C8_drawParams.
typedef struct CutDrawParams {
    s16 uvOffset;               // 0x00 -> scratchpad +0x3C6 uvOffset (always 0)
    s16 clutOffset;         // 0x02 -> scratchpad +0x3C4, which the model emitters add into each textured prim's clut
                            //      word (Model_EmitFT4_8001A5B8); the clut draw commands put packet halfword 0 x 64 here, others 0
    s16 emitFlags;          // 0x04 -> scratchpad +0x3F4 (as a byte), the emitters' flags byte (Model_EmitFT4_8001A5B8 tests
                            //      bits 1/2/4): 2 for boned models, 0 for room-format ones (CmdDrawObjectScaled briefly sets 1)
    s16 unk6;               // 0x06 always 0; not read by Cutscene_DrawModel
} CutDrawParams;

// One text group of the scene's text block (Cutscene_LoadText_8013A910); D_8013C7C8_textEntries
// points at the first, D_8013C784_textCount counts them.
typedef struct CutTextEntry {
    u16 from;               // 0x00 first id of the range Cutscene_FindText_8013AD08 matches
    u16 to;                 // 0x02 last id of the range
    u16 off;                // 0x04 byte offset of the text from the block start (the count word)
    u16 count;              // 0x06 byte length; Cutscene_LoadText replaces it with the line count
} CutTextEntry;

// One ring point: built as an SVECTOR, read back as a screen xy word.
typedef union CutRingPt {
    SVECTOR v;
    u32 xy;
} CutRingPt;

// A packet colour word: the colour in the low three bytes, the GPU code in b[3].
typedef union RgbCode {
    u32 w;
    u8 b[4];
} RgbCode;

// The unused 15-segment ring: D_8013C600_ring, 0x170 bytes. Cutscene_InitRing_8013A4D0 builds it and
// Cutscene_DrawRing_8013A6F4 draws it; neither has a caller.
typedef struct CutRing {
    CutRingPt a[15];          // 0x000 DrawRing: every point set to the screen position, then gteMIMefunc(a, b, 15, weight) (words read back as screen xy)
    CutRingPt b[15];          // 0x078 InitRing: the inner radius rotated in 15 steps (z = 0)
    CutRingPt c[15];          // 0x0F0 InitRing: the outer points; DrawRing adds the screen position to their x/y
    RgbCode rgbc;           // 0x168 colour and GPU code (b[3]): InitRing copies its CVECTOR here, DrawRing sets the code byte to 0x29 (alias D_8013C768_ringColor)
    s32 inited;             // 0x16C 1 once InitRing ran (alias D_8013C76C_ringInited)
} CutRing;

// defined elsewhere; declared here for the prototypes below
struct BoundModel;
struct Prim;
struct PrimSet;
struct Unk801396E4;
struct UnkArg8013808C;
struct UnkBA20Arg3;

// src/overlays/cutscene/cutscene_cmd.c
extern void Cutscene_CmdSetCameraScaled_80138114(s32 cmd, struct UnkArg8013808C *args);
extern void Cutscene_CmdFadeTile_801383D4(s32 cmd, u8 *args);
extern void Cutscene_BuildMatrix_801396E4(struct Unk801396E4 *mtx, s16 *key, s32 mode);
extern void Cutscene_AllocWork_80137DA0(void);

// src/overlays/cutscene/cutscene_object.c
extern void Cutscene_BindObjects_8013998C(u32 *data);
extern void Cutscene_GetMaxCounts_80139930(s32 *vertCount, s32 *colourCount);
extern s32 Cutscene_GetObject_80139950(s16 idx);
extern void Cutscene_FreeObjects_80139E2C(void);
extern u8 Cutscene_GetObjectFlags_80139E64(s32 idx);
extern void Cutscene_ClearObjectFlags_80139E80(void);

// src/overlays/cutscene/cutscene_prim_flags.c
extern s32 Cutscene_SetPrimFlags_8013B940(struct Prim *prims, s32 n, struct PrimSet *flags);

// src/overlays/cutscene/cutscene_text.c
extern void Cutscene_LoadText_8013A910(s32 *data);
extern void Cutscene_ClearWords_8013AB38(s32 *dst, s32 size);
extern void Cutscene_CdReadStart_8013AE10(s32 dst, CdlFILE *file);
extern void Cutscene_RestoreTextClut_8013AAE0(void);
extern s32 Cutscene_CdReadBusy_8013AEF0(void);

// src/overlays/cutscene/cutscene_vram.c
extern void Cutscene_DrawModel_8013BA20(void *ot, void *verts, struct BoundModel *obj, struct UnkBA20Arg3 *params);
extern void Cutscene_SaveRestoreVram_8013BAF0(s32 restore);

// src/overlays/cutscene/cutscene_play.c
extern s32 Cutscene_PlayScene_80136074(s32 scene);

#endif
