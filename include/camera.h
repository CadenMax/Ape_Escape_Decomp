#ifndef CAMERA_H
#define CAMERA_H

// The camera system. Evidence: docs/camera.md.
//
// D_800E6990_cameraCtl (CameraCtl, 0x7C bytes) picks which camera actor drives the
// view and blends between them. D_800B4E00_cameras is a POINTER to 12 camera actors
// (CameraActor, 0xB0 bytes each) that func_80047774 allocates with
// func_8008C298(0x840) when a room loads. Camera_Update_80047BF0 runs them each frame
// and writes Game.cameraEye / Game.cameraAt.
//
// Several CameraCtl fields also have their own alias symbols (D_800E6996,
// D_800E69A0, D_800E69A8, D_800E69C2, D_800E69C8, D_800E69D6, ...). Keep those as
// they are: changing the symbol can change how the compiler shares address loads.

// A camera zone: an axis-aligned box in the room's camera data (0x30 bytes).
// Spike standing inside it (func_8004BDB8) starts its camera script (func_8004BF40).
typedef struct CameraZone {
    s16 script;             // 0x00 index into the script list whose name matches (func_80047774)
    u16 flags;              // 0x02 bits 0-3 camera actor running it, 13-14 mode (3 = disabled), 15 entered
    s16 x, y, z;            // 0x04 box centre
    s16 w, h, d;            // 0x0A box size
    s32 name[8];            // 0x10 32-byte name, matched against CameraScriptRef.name
} CameraZone;

// A camera script list entry (0x28 bytes). A script's address is the list's
// base plus `offset` (func_8004BAF8).
typedef struct CameraScriptRef {
    u16 flags;              // 0x00 copied into the matching zone's flags (func_80047774)
    u16 offset;             // 0x02 script offset from the list base
    u8 pad4[4];
    s32 name[8];            // 0x08 32-byte name
} CameraScriptRef;

typedef struct CameraCtl {
    u16 zoneCount;          // 0x00 number of CameraZones
    u16 camCount;           // 0x02 live camera actors (func_80047204 ++, func_800472B0 --)
    u16 curIdx;             // 0x04 camera actor driving the view (func_80046DCC)
    u16 curType;            // 0x06 its type (D_800E6996)
    struct CameraActor *cur; // 0x08 &D_800B4E00_cameras[curIdx]; func_80048010 reads its eye/at
    u8 zoneDelay;           // 0x0C zone-change debounce (func_8004BF40)
    u8 zone;                // 0x0D zone Spike is in, 0xFF = none (D_800E699D)
    u8 selIdx;              // 0x0E camera chosen by func_80046E08
    u8 selKind;             // 0x0F its kind (1 follow, 2 look, 3 radar, 4/5 zone camera)
    SVECTOR shift;          // 0x10 added to eye and at once, then cleared (Camera_Update; D_800E69A0)
    u8 followCam;           // 0x18 type-1 follow camera (D_800E69A8)
    u8 lookCam;             // 0x19 type-2 camera for lookMode / slingshotAim
    u8 radarCam;            // 0x1A type-3 camera for radarView
    u8 zoneCam;             // 0x1B the zone's camera, 0xFF = none (D_800E69AB)
    SVECTOR fromEye;        // 0x1C eye when the camera switched (blend start)
    SVECTOR fromAt;         // 0x24 at when the camera switched
    s16 geomScreen;         // 0x2C passed to SetGeomScreen (func_80046DA0; 0x148)
    u8 blendMode;           // 0x2E how blend decays (func_80048010; 3 = cut)
    u8 denyBlink;           // 0x2F 12 when a view change is refused; HUD blinks while it counts down
    u16 blend;              // 0x30 0x80 = all fromEye/fromAt, 0 = all the camera (func_80048010)
    u8 lookMode;            // 0x32 1 = L1 look view (func_800483B8; D_800E69C2)
    u8 unk33;               // 0x33
    s16 eyeYOverride;       // 0x34 replaces the follow camera's eyeOfsY when useEyeY
    s16 distOverride;       // 0x36 replaces the follow camera's baseDist when useDist
    u8 radarView;           // 0x38 1 = Monkey Radar close-up (func_8004877C; D_800E69C8)
    u8 pad39;
    u8 flashCount;          // 0x3A frames of screen flash left (func_80046998 / func_80046A98)
    u8 flashLevel;          // 0x3B passed to func_800469B0 (full-screen prim)
    s8 flashStep;           // 0x3C added to flashLevel each frame
    u8 pad3D;
    u8 unk3E;               // 0x3E nonzero skips the zone check (func_8004BC10 sets it)
    u8 useEyeY;             // 0x3F eyeYOverride is active (camera script op 3)
    u8 useDist;             // 0x40 distOverride is active (camera script op 4)
    u8 forced;              // 0x41 a scripted camera was forced (func_8004BC10/BC7C/BCBC)
    u8 unk42;               // 0x42 forces the follow camera (D_800E69D2)
    u8 unk43;               // 0x43
    u8 unk44;               // 0x44
    u8 pad45;
    u8 slingshotAim;        // 0x46 1 = Slingshot targeting view (func_8004B4D8; D_800E69D6)
    u8 followDone;          // 0x47 the follow camera already ran this frame (func_80049614)
    u8 unk48;               // 0x48 probably "radar target is high" (func_80047F00)
    u8 pad49[3];
    CameraZone *zones;      // 0x4C
    s32 tblBase;            // 0x50 Game.cameraTable: base of the table scripts
    u16 *dataBase;          // 0x54 cameraData + hdr+0xE: u16 count, then dataList (base of the data scripts)
    CameraScriptRef *tblList;  // 0x58 Game.cameraTable + 8
    CameraScriptRef *dataList; // 0x5C dataBase + 8 bytes
    u8 *eventCams;          // 0x60 32-byte event cameras (EventCam_Start)
    u8 *seqCams;            // 0x64 32-byte entries played in order (func_8004D75C / func_8004D7C0; D_800E69F4)
    u16 eventCamCount;      // 0x68
    u16 seqCamCount;        // 0x6A
    SVECTOR focus;          // 0x6C point the cameras track (Spike, or the radar target: func_80047DC4 / func_80047F00)
    SVECTOR focusDir;       // 0x74 facing of that point
} CameraCtl;                // 0x7C: func_80010B50 clears 0x1F words; D_800E6A10_camShake is at +0x80

// A camera actor: D_800B4E00_cameras[12], 0xB0 bytes each.
// Types: 1 follow (func_800482E0), 2 look/aim (func_80048474), 3 radar close-up
// (func_8004877C), 4/5 zone and event cameras that run camera scripts
// (CameraScript_Run_8004C338, moved by func_8004CA90).
typedef struct CameraActor {
    u8 type;                // 0x00 0 = free
    u8 unk1;                // 0x01
    u8 slot;                // 0x02 own index (func_80047204); script op 2 frees it
    u8 unk3;                // 0x03 nonzero hands motion to func_8004D8A0 (script op 23)
    s16 baseDist;           // 0x04 default distance (0x460)
    s16 eyeOfsY;            // 0x06 eye height above the focus (-0x172)
    s16 atOfsY;             // 0x08 look-at height above the focus (-0x6E)
    SVECTOR eye;            // 0x0A camera position
    SVECTOR at;             // 0x12 look-at point
    s16 unk1A;              // 0x1A probably the last focus position (func_80048DF0)
    s16 unk1C;              // 0x1C
    s16 unk1E;              // 0x1E
    u8 pad20[0xC];
    s32 unk2C;              // 0x2C
    u8 stillFrames;         // 0x30 frames the focus hasn't moved (func_80048DF0)
    u8 unk31;               // 0x31
    u8 unk32;               // 0x32 probably a re-centre timer (0x18 in func_80047674)
    u8 snap;                // 0x33 nonzero = switch to this camera with a cut (func_80046E08)
    u8 unk34;               // 0x34
    u8 unk35;               // 0x35
    u8 unk36;               // 0x36
    u8 unk37;               // 0x37
    s32 dist;               // 0x38 distance from the focus (orbit radius in script mode 5)
    s32 unk3C;              // 0x3C
    s32 yaw;                // 0x40 heading around the focus (Math_AngleXZ)
    s32 unk44;              // 0x44
    s32 facing;             // 0x48 heading behind the focus direction (func_80048DF0)
    s32 yawDiff;            // 0x4C yaw - facing, wrapped to +-0x800
    u8 pad50[2];
    s16 unk52;              // 0x52
    u8 pad54[6];
    s16 unk5A;              // 0x5A
    u8 pad5C[4];
    s32 unk60;              // 0x60 probably the focus turn rate (cross of old/new focusDir)
    SVECTOR unk64;          // 0x64 previous focusDir (func_80048DF0)
    s16 unk6C;              // 0x6C
    s16 unk6E;              // 0x6E
    s32 unk70;              // 0x70
    s32 unk74;              // 0x74
    u8 pad78[8];
    u8 unk80;               // 0x80
    u8 unk81;               // 0x81
    u8 pad82[2];
    s16 *script;            // 0x84 camera script program counter (CameraScript_Run)
    s16 timer;              // 0x88 frames left; nonzero pauses the script
    s16 duration;           // 0x8A timer's start value
    s16 orbitSpeed;         // 0x8C angle step in script mode 5
    u8 zoneMode;            // 0x8E zone flags bits 13-14 (func_8004BAF8); 1 = kind 5
    u8 unk8F;               // 0x8F
    u8 mode;                // 0x90 script motion mode (func_8004CA90: 2, 5, 7, 8, 9)
    u8 aim;                 // 0x91 focus source for func_8004B914 (0 Spike, 1 none, 2 zone point)
    u8 unk92;               // 0x92 script ops 14/15
    u8 zoneIdx;             // 0x93 zone that owns this camera, 0xFF = none
    SVECTOR ofs;            // 0x94 direction / offset for modes 7-9
    SVECTOR vel;            // 0x9C per-frame step (mode 7; mode 5 uses vx for dist, vy for height)
    s16 aimFwd;             // 0xA4 aim distance ahead of Spike (func_8004B914; script op 13)
    s16 aimUp;              // 0xA6 aim height
    SVECTOR anchor;         // 0xA8 fixed point for modes 8/9
} CameraActor;

#endif
