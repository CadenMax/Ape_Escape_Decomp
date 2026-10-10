#include "ctx.h"
#include "game.h"
#include "camera.h"

typedef struct {
    u16 magic;
    u8 magic2;                          // 0x4D 'M': with magic 0x4143 the header starts "CAM"
    u8 pad3;
    u16 zoneCount;                      // number of CameraZones
    u16 seqCamCount;                    // number of sequence cameras
    u16 eventCamCount;                  // number of event cameras
    u16 seqCamsOfs;                     // byte offset of the sequence cameras from the header
    u16 eventCamsOfs;                   // byte offset of the event cameras from the header
    u16 dataOfs;                        // byte offset of the data script list (u16 count; the entries start 8 bytes after it)
} Hdr;

extern CameraCtl D_800E6990_cameraCtl;
extern Game D_800EC410_game;
extern Hdr D_800AF200_defaultCameraData;
extern CameraActor *D_800B4E00_cameras;
extern s32 D_800B4E04_radarTarget;
extern s32 D_800A4DA0_strCameraNameError;
extern SVECTOR D_800F4670_cameraEye[2];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0_cameraRot[];

extern void Camera_SetGeomScreen_80046DA0(s32);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void printf(s32 *, s32 *);
extern u8 *Mem_BumpAlloc_8008C298(s32);
extern s32 Camera_Create_80047204(s32, void *);
extern void Camera_SetScript_8004BAF8(s32, s32, s32, s32);
extern void Camera_SetCurrent_80046DCC(s32);
extern void Camera_LookAt_80046690(SVECTOR *, SVECTOR *, void *, void *, s32);
extern void Camera_StopShake_80048A0C(void);
extern void EventCam_Clear_8004D110(void);

void Camera_InitRoom_80047774(void) {
    SVECTOR sv;
    u8 *q;
    SVECTOR *d;
    s32 k;
    s32 off;
    s32 j;
    Hdr *hdr;
    u8 *base;
    u16 *cnt;
    CameraScriptRef *list;
    CameraScriptRef *l;
    CameraZone *e;
    CameraZone *ent;
    CameraZone *e2;
    u16 f;
    s32 *ek;
    s32 *lk;
    s32 r;

    q = (u8 *)&D_800E6990_cameraCtl;
    for (k = 0; k < sizeof(D_800E6990_cameraCtl); k++) {
        *q++ = 0;
    }
    d = &D_800E6990_cameraCtl.shift;
    d->vx = 0;
    d->vy = 0;
    d->vz = 0;
    D_800E6990_cameraCtl.zoneCount = 0;
    D_800E6990_cameraCtl.scriptCam = 0xFF;
    D_800E6990_cameraCtl.zone = 0xFF;
    D_800E6990_cameraCtl.unk43 = 0;
    D_800E6990_cameraCtl.unk44 = 0;
    D_800E6990_cameraCtl.lookMode = 0;
    D_800E6990_cameraCtl.unk33 = 0;
    D_800E6990_cameraCtl.locked = 0;
    D_800E6990_cameraCtl.forced = 0;
    D_800E6990_cameraCtl.forceFollow = 0;
    D_800E6990_cameraCtl.useEyeY = 0;
    D_800E6990_cameraCtl.useDist = 0;
    D_800E6990_cameraCtl.denyBlink = 0;
    D_800E6990_cameraCtl.radarView = 0;
    D_800E6990_cameraCtl.zoneDelay = 0;
    D_800E6990_cameraCtl.geomScreen = 0x148;
    Camera_SetGeomScreen_80046DA0(0x148);
    D_800E6990_cameraCtl.blend = 0;
    D_800E6990_cameraCtl.blendMode = 0;
    Camera_EndSlingshotAim_8004B530();
    hdr = (Hdr *)D_800EC410_game.cameraData;
    D_800E6990_cameraCtl.tblBase = (s32)D_800EC410_game.cameraTable;
    base = (u8 *)hdr;
    D_800E6990_cameraCtl.tblList = (CameraScriptRef *)((s32)D_800EC410_game.cameraTable + 8);
    if (hdr != (Hdr *)0x80154000 && hdr->magic == 0x4143 && hdr->magic2 == 0x4D) {
        *(u8 *)hdr = 0x78;
    } else {
        hdr = &D_800AF200_defaultCameraData;
    }
    //  Keep the count load before the entries store and publish the count last.
    // The scopes preserve GCC 2.8.1's register weights and scheduling boundaries.
    D_800E6990_cameraCtl.zoneCount = ({
        u16 count = hdr->zoneCount;
        CameraZone *entries = (CameraZone *)(base + 0x10);
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                do {
                                    D_800E6990_cameraCtl.zones = entries;
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        count;
    });
    D_800E6990_cameraCtl.dataBase = (u16 *)(base + hdr->dataOfs);
    D_800E6990_cameraCtl.dataList = (CameraScriptRef *)(D_800E6990_cameraCtl.dataBase + 4);
    D_800E6990_cameraCtl.eventCamCount = hdr->eventCamCount;
    D_800E6990_cameraCtl.eventCams = (u8 *)D_800EC410_game.cameraData + hdr->eventCamsOfs;
    D_800E6990_cameraCtl.seqCamCount = hdr->seqCamCount;
    D_800E6990_cameraCtl.seqCams = (u8 *)D_800EC410_game.cameraData + hdr->seqCamsOfs;
    ent = D_800E6990_cameraCtl.zones;
    cnt = D_800E6990_cameraCtl.dataBase;
    list = D_800E6990_cameraCtl.dataList;
    for (k = 0; k < D_800E6990_cameraCtl.zoneCount; k++) {
        j = 0;
        ek = ent[k].name;
        off = k;
        r = k;
        if (*cnt != 0) {
            e = &ent[k];
            l = list;
            // the do/while(0) wrappers in this search keep GCC's register weights and scheduling, and the
            // search loop is a goto loop (a do/while gets loop-optimized); needed for the byte match
        loop:
            do { lk = l->name; } while (0);
            if (ek[0] != lk[0] || ek[1] != lk[1] || ek[2] != lk[2] || ek[3] != lk[3] ||
                ek[4] != lk[4] || ek[5] != lk[5] || ek[6] != lk[6] || ek[7] != lk[7]) {
                do { do { if (j == *cnt - 1) { do { printf(&D_800A4DA0_strCameraNameError, ek); } while (0); } } while (0); } while (0);
            } else {
                do { do { e->script = j; e->flags = l->flags; } while (0); } while (0);
                continue;
            }
            l++;
            j++;
            if (j < *cnt) {
                goto loop;
            }
        }
    }
    D_800E6990_cameraCtl.camCount = 0;
    D_800B4E00_cameras = (CameraActor *)Mem_BumpAlloc_8008C298(0x840);
    for (k = 0; k < 12; k++) {
        D_800B4E00_cameras[k].type = 0;
    }
    sv = D_800EC410_game.cameraEye;
    e2 = D_800E6990_cameraCtl.zones;
    D_800E6990_cameraCtl.followCam = Camera_Create_80047204(1, &sv);
    D_800E6990_cameraCtl.lookCam = Camera_Create_80047204(2, &sv);
    D_800E6990_cameraCtl.radarCam = Camera_Create_80047204(3, &sv);
    for (k = 0; k < D_800E6990_cameraCtl.zoneCount; k++) {
        f = e2[k].flags;
        e2[k].flags = f & 0xFFF0;
        if ((f & 0x6000) == 0x2000) {
            r = Camera_Create_80047204(5, &e2[k].x);
            off = r & 0xF;
            e2[k].flags = (e2[k].flags & 0xFFF0) | off;
            Camera_SetScript_8004BAF8(r, e2[k].script, (e2[k].flags >> 13) & 3, 1);
        }
    }
    D_800E6990_cameraCtl.selIdx = D_800E6990_cameraCtl.followCam;
    Camera_SetCurrent_80046DCC(D_800E6990_cameraCtl.followCam);
    Camera_LookAt_80046690(&D_800F4670_cameraEye[0], &D_800F4670_cameraEye[1], D_800E7980_viewMatrix, D_800EC3F0_cameraRot, 0);
    D_800B4E04_radarTarget = 0;
    Camera_StopShake_80048A0C();
    EventCam_Clear_8004D110();
}
