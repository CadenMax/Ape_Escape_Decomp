// camera_script.c: the scripted cameras (camera zones that start a table or room-data camera script,
// the 16-bit script interpreter and its motion modes, the stage-clear / leave-stage / capture shots, the
// zoom-blur afterimage), 0x8004B8A0-0x8004D10C, Camera_GetAimDir .. Camera_DrawZoomBlur in address order.
// One of the developers' original files, recovered from the link layout: nop padding closes the text on
// both sides (2 words after Camera_ClearFollowTimers, 1 before EventCam_Clear at 0x8004D110); its rodata
// (from 0x800A4DD0, incl. "camera script error!!") and data (D_800AF210_zoomBlurTimer,
// D_800AF211_scriptLookDown) are its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "player.h"
#include "camera.h"
#include "game.h"

#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define getaddr(p) ((u32) ((P_TAG *) (p))->addr)
#define addPrim(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
#define setlen(p, _len) (((P_TAG *) (p))->len = (u8) (_len))
#define getTPage(tp, abr, x, y)                                                    ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) |                (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

// Game.cameraEye as Camera_GetEye_800470EC copies it: two words.
typedef struct EyeWords {
    s32 unk00;
    s32 unk04;
} EyeWords;

// The Game fields above +0x8000, read through D_800F4410_gameHi (= D_800EC410_game + 0x8000).
typedef struct {
    u8 pad0[0x260];
    s16 cameraEyeX;                     // Game.cameraEye.vx (gameHi + 0x260 = game + 0x8260)
    s16 pad262;
    s16 cameraEyeZ;                     // Game.cameraEye.vz (game + 0x8264)
} GameHi;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;
extern Game D_800EC410_game;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800AF211_scriptLookDown;
extern Vec3s D_800B4E48_playerBodyPoint;
extern CameraActor *D_800B4E00_cameras;
extern s8 D_800E69AB_camScriptCam;
extern u8 D_800AF210_zoomBlurTimer;
extern u16 D_800AE9D0_rand1;
extern s32 D_800B4E04_radarTarget;
extern u8 D_800E699D_camZone;
extern GameHi D_800F4410_gameHi;
extern Vec3s D_800F4670_cameraEye;
extern char D_800A4DE4_strCameraScriptError[];

extern void Effect_Spawn_80069918(s32 arg0, Vec3s *arg1);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Camera_GetEye_800470EC(EyeWords *);
extern s32 Camera_Create_80047204(s32, EyeWords *);
extern void Camera_SetCurrent_80046DCC(s32);
extern void Camera_EndRadarView_80048768(void);
extern void Sound_PlaySE_800878D0(s32);
extern void memset(void *, s32, s32);
extern void Camera_Free_800472B0(s32);
extern void Camera_Select_80046E08(void);
extern void printf(char *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Camera_ResetFollowToEye_80049534(void);
extern void Camera_CallMotionHook_8004D8A0(CameraActor *, s32);

s32 Camera_StartScript_8004BB88(s32 id, s32 keepCur, s32 fromData);

void Camera_GetAimDir_8004B8A0(CameraActor *cam, s32 mode, SVECTOR *out) {
    switch (mode) {
    case 0:
        *out = D_800EC2A0_player.dir;
        break;
    case 1:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    case 2:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    }
}

void Camera_GetAimPoint_8004B914(CameraActor *cam, s32 mode, SVECTOR *out) {
    SVECTOR dir;

    switch (mode) {
    case 0:
        out->vx = D_800EC2A0_player.posX;
        out->vy = D_800EC2A0_player.posY - 0x80;
        out->vz = D_800EC2A0_player.posZ;
        Camera_GetAimDir_8004B8A0(cam, 0, &dir);
        out->vx += (dir.vx * cam->aimFwd) >> 12;
        out->vz += (dir.vz * cam->aimFwd) >> 12;
        out->vy += cam->aimOfsY;
        break;
    case 1:
        break;
    case 2:
        *out = D_800E6980_camZoneBox.centre;
        break;
    }
}

void CameraScript_Event_8004BA2C(s32 event) {
    switch (event) {
    case 1:
        break;
    case 2:
        Game_Transition_8005D130(0x13, D_800EC410_game.room, D_800EC410_game.entrance);
        Camera_StartScript_8004BB88(1, 0, 0);
        D_800E6990_cameraCtl.forced = 1;
        D_800E6990_cameraCtl.blend = 0;
        break;
    case 3:
        Effect_Spawn_80069918(0x119, &D_800B4E48_playerBodyPoint);
        Pad_Vibrate_8001418C(1, 0xB4, 9);
        break;
    case 4:
        D_800AF211_scriptLookDown = 1;
        break;
    case 5:
        D_800AF211_scriptLookDown = 0;
        break;
    }
}

void Camera_SetScript_8004BAF8(s32 idx, s32 id, s8 mode, s32 fromData) {
    CameraActor *cam;
    s32 addr;

    cam = &D_800B4E00_cameras[idx];
    cam->zoneMode = mode;
    cam->duration = 0;
    cam->timer = 0;

    if (fromData == 0) {
        addr = D_800E6990_cameraCtl.tblBase + D_800E6990_cameraCtl.tblList[id].offset;
    } else {
        addr = (s32)D_800E6990_cameraCtl.dataBase + D_800E6990_cameraCtl.dataList[id].offset;
    }

    cam->script = (s16 *)addr;
}

s32 Camera_StartScript_8004BB88(s32 id, s32 keepCur, s32 fromData) {
    EyeWords eye;
    s32 idx;

    Camera_GetEye_800470EC(&eye);
    idx = Camera_Create_80047204(4, &eye);
    Camera_SetScript_8004BAF8(idx, id, 0, fromData);

    if (keepCur == 0) {
        Camera_SetCurrent_80046DCC(idx);
        D_800E69AB_camScriptCam = idx;
    }

    return idx;
}

// Stage-clear camera: forced table script 4 (blend 0), ends the radar view, sets locked (no zone check), 0x18 frames of zoom blur, SE 9 and 0xA; caller Transition_StageClearInit_8009551C
void Camera_StartStageClearShot_8004BC10(void) {
    Camera_StartScript_8004BB88(4, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    Camera_EndRadarView_80048768();
    D_800E6990_cameraCtl.locked = 1;
    D_800AF210_zoomBlurTimer = 0x18;
    Sound_PlaySE_800878D0(9);
    Sound_PlaySE_800878D0(0xA);
}

// forced table camera script 1 (forced, blend 0) and ends the radar view; caller Transition_LeaveStageInit_8009554C right after Player_WarpToEntrance(1, room, 1)
void Camera_StartLeaveStageShot_8004BC7C(void) {
    Camera_StartScript_8004BB88(1, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    Camera_EndRadarView_80048768();
}

// SE 0x52, then forced table camera script 2 or 3 (bit 8 of the D_800AE9D0_rand1 = x*5+1 generator), clears radarView and D_800B4E04_radarTarget; caller Capture_Update_8007C300 (player mode 8) case 0x26 and bns.0BC000
void Camera_StartCaptureShot_8004BCBC(void) {
    u16 rnd;

    Sound_PlaySE_800878D0(0x52);
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;
    Camera_StartScript_8004BB88(((rnd >> 8) & 1) | 2, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    D_800E6990_cameraCtl.radarView = 0;
    D_800B4E04_radarTarget = 0;
}

void Camera_SetAllZonesPersistent_8004BD2C(void) {
    s32 i;
    CameraZone *p;

    p = D_800E6990_cameraCtl.zones;
    i = 0;

    if (D_800E6990_cameraCtl.zoneCount != 0) {
        do {
            i += 1;
            p->flags |= 0x6000;
            p++;
        } while (i < (s32) D_800E6990_cameraCtl.zoneCount);
    }
}

void Camera_SetZonePersistent_8004BD74(s32 zone) {
    // >= lets zone == zoneCount through (one past the last zone)
    if ((s32) D_800E6990_cameraCtl.zoneCount >= zone) {
        D_800E6990_cameraCtl.zones[zone].flags |= 0x6000;
    }
}

s32 Camera_FindZone_8004BDB8(SVECTOR *p) {
    SVECTOR v[4];
    CameraZone *e;
    s32 i;
    s16 x, y, z;
    s16 hw, hh, hd;
    s16 x0, x1, y0, y1, z0, z1;

    e = D_800E6990_cameraCtl.zones;

    if (D_800E6990_cameraCtl.zoneCount == 0) {
        return -1;
    }

    for (i = 0; i < D_800E6990_cameraCtl.zoneCount; i++) {
        if ((e[i].flags & 0x6000) == 0x6000) {
            continue;
        }

        if ((e[i].flags & 0x8300) == 0x8100) {
            continue;
        }

        x = e[i].x;
        y = e[i].y;
        z = e[i].z;
        hw = e[i].w / 2;
        hh = e[i].h / 2;
        hd = e[i].d / 2;
        x0 = x - hw;
        x1 = x + hw;
        y0 = y - hh;
        y1 = y + hh;
        z0 = z - hd;
        z1 = z + hd;
        v[0].vx = x0;
        v[2].vx = x0;
        v[0].vy = y0;
        v[0].vz = z0;
        v[3].vx = x0;
        v[1].vx = x1;
        v[1].vy = y0;
        v[1].vz = z0;
        v[2].vy = y0;
        v[2].vz = z1;
        v[3].vy = y1;
        v[3].vz = z0;
        if (x0 < p->vx && p->vx < x1 && z0 < p->vz && p->vz < z1 && y0 < p->vy && p->vy < y1) {
            return i;
        }
    }

    return -1;
}

void Camera_UpdateZone_8004BF40(void) {
    SVECTOR probe;
    SVECTOR pos;
    CameraZone *nodes;
    CameraZone *prev;
    CameraActor *cam;
    s32 next;
    s32 idx;
    s32 camIdx;
    u16 flags;

    memset(&pos, 0, 8);
    pos.vx = D_800EC2A0_player.posX;
    pos.vy = D_800EC2A0_player.posY - 0x80;
    pos.vz = D_800EC2A0_player.posZ;
    probe = pos;
    nodes = D_800E6990_cameraCtl.zones;

    if (D_800E6990_cameraCtl.zoneDelay != 0) {
        D_800E6990_cameraCtl.zoneDelay--;
    }

    next = Camera_FindZone_8004BDB8(&probe);
    if (next == -1) {
        next = 0xFF;
    }

    if (next == D_800E6990_cameraCtl.zone) {
        return;
    }

    if (D_800E6990_cameraCtl.zoneDelay == 0) {
        D_800E6990_cameraCtl.zoneDelay = 1;
    }

    if (D_800E6990_cameraCtl.zoneDelay != 1) {
        return;
    }

    D_800E6990_cameraCtl.zoneDelay = 0;

    if (next == 0xFF) {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            prev = &nodes[D_800E6990_cameraCtl.zone];
            flags = prev->flags;
            if ((flags & 0xF) != 0) {
                if (((flags & 0x6000) == 0) || ((flags & 0x6000) == 0x6000)) {
                    Camera_Free_800472B0(flags & 0xF);
                }
            }

            D_800E6990_cameraCtl.scriptCam = 0xFF;
            D_800E6990_cameraCtl.useEyeY = 0;
            D_800E6990_cameraCtl.useDist = 0;
            D_800E6990_cameraCtl.forceFollow = 0;
            Camera_Select_80046E08();
        }
    } else {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            prev = &nodes[D_800E6990_cameraCtl.zone];
            flags = prev->flags;
            if (((flags & 0xF) != 0) && ((flags & 0x6000) == 0)) {
                Camera_Free_800472B0(flags & 0xF);
            }
        }

        D_800E6990_cameraCtl.useEyeY = 0;
        D_800E6990_cameraCtl.useDist = 0;
        D_800E6990_cameraCtl.forceFollow = 0;
        D_800E6990_cameraCtl.scriptCam = 0xFF;

        if (next >= 0) {
            D_800E6980_camZoneBox.centre.vx = nodes[next].x;
            D_800E6980_camZoneBox.centre.vy = nodes[next].y;
            D_800E6980_camZoneBox.centre.vz = nodes[next].z;
            D_800E6980_camZoneBox.half.vx = nodes[next].w / 2;
            D_800E6980_camZoneBox.half.vy = nodes[next].h / 2;
            D_800E6980_camZoneBox.half.vz = nodes[next].d / 2;
        }

        if ((nodes[next].flags & 0x8000) == 0) {
            nodes[next].flags |= 0x8000;
        }

        idx = nodes[next].flags & 0xF;
        if (idx != 0) {
            D_800E6990_cameraCtl.scriptCam = idx;
            cam = &D_800B4E00_cameras[D_800E6990_cameraCtl.scriptCam];
            cam->timer = cam->duration;

            if ((nodes[next].flags & 0x6000) == 0) {
                cam->eye = D_800EC410_game.cameraEye;
                cam->at = D_800EC410_game.cameraAt;
            }
        } else {
            if ((nodes[next].flags & 0x6000) == 0x4000) {
                camIdx = Camera_StartScript_8004BB88(nodes[next].script, 1, 1);
            } else {
                camIdx = Camera_StartScript_8004BB88(nodes[next].script, 0, 1);
            }

            nodes[next].flags = (nodes[next].flags & 0xFFF0) | (camIdx & 0xF);
            D_800B4E00_cameras[camIdx].zoneIdx = next;
        }
    }

    D_800E699D_camZone = next;
}

void Camera_InitScripted_8004C304(CameraActor *cam) {
    cam->mode = 0;
    cam->aim = 0;
    cam->unk92 = 0;
    cam->motionHook = 0;
    cam->snap = 0;
    D_800AF210_zoomBlurTimer = 0;
    cam->duration = 0;
    cam->timer = 0;
    cam->script = 0;
    D_800AF211_scriptLookDown = 0;
}

// Camera-script interpreter: an unknown opcode prints "camera script error!!
// ..(%d)" (D_800A4DE4_strCameraScriptError). Runs 16-bit opcodes from o->script (o->timer nonzero
// pauses it). Opcode 22 <n> calls CameraScript_Event_8004BA2C(n), whose case 2 leaves the
// stage (exit reason 0x13, then 0x14 and 8 -> results), so reaching a stage's
// exit/goal runs through a camera script.
void CameraScript_Run_8004C338(CameraActor *o) {
    SVECTOR p10;
    SVECTOR d;
    SVECTOR p20;
    SVECTOR p28;
    SVECTOR p30;
    SVECTOR p38;
    s16 *pc;
    s16 *scr;
    s32 done;
    s16 op;
    s32 n;
    s32 a;
    s32 r;
    s16 v1, v2, v3, v4, v5, v6, v7, v8, v9;
    s32 n2;
    s32 k;

    done = 0;
    scr = (s16 *)0x1F800000;

    if (o->script == 0 || o->timer != 0) {
        return;
    }

    pc = o->script;
    do {
        op = *(u16 *)pc;
        pc++;
        k = op;
        switch (k) {
        default:
            printf(D_800A4DE4_strCameraScriptError, k);
            done = 1;
            break;
        case 1:
            done = 1;
            pc = (s16 *)((u8 *)pc + *pc);
            break;
        case 10:
            o->aim = 0;
            o->aimOfsY = 0;
            o->aimFwd = 0;
            break;
        case 11:
            o->aim = 1;
            o->aimOfsY = 0;
            o->aimFwd = 0;
            break;
        case 12:
            o->aim = 2;
            o->aimOfsY = 0;
            o->aimFwd = 0;
            break;
        case 13:
            o->aimFwd = *pc++;
            o->aimOfsY = *pc++;
            break;
        case 14:
            o->unk92 = 0;
            break;
        case 15:
            o->unk92 = 1;
            break;
        case 22:
            a = *pc++;
            o->script = pc;
            CameraScript_Event_8004BA2C(a);
            pc = o->script;
            break;
        case 3:
            v1 = *pc++;
            D_800E6990_cameraCtl.useEyeY = 1;
            D_800E6990_cameraCtl.eyeYOverride = v1;
            break;
        case 4:
            v2 = *pc++;
            D_800E6990_cameraCtl.useDist = 1;
            D_800E6990_cameraCtl.distOverride = v2;
            break;
        case 21:
            scr[0] += *pc++;
            scr[1] += *pc++;
            scr[2] += *pc++;
            break;
        case 26:
            a = *pc;
            Camera_GetAimPoint_8004B914(o, o->aim, &p10);
            d.vy = 0;
            d.vx = D_800F4410_gameHi.cameraEyeX - p10.vx;
            d.vz = D_800F4410_gameHi.cameraEyeZ - p10.vz;
            VectorNormalSS(&d, &d);
            r = Math_AngleXZ_80046360(d.vx, d.vz);
            pc++;

            if (o->aim == 0) {
                o->yaw = r;
                o->dist = a;
            }

            o->eye.vx = p10.vx + (d.vx * a >> 12);
            o->eye.vy = p10.vy + *pc;
            o->eye.vz = p10.vz + (d.vz * a >> 12);
            o->at = p10;
            pc++;
            break;
        case 16:
            a = (*pc++ << 12) / 360;
            n = *pc;
            // volatile: schedules the o->aim load ahead of the *pc load; needed for the byte match
            Camera_GetAimPoint_8004B914(o, *(volatile u8 *)&o->aim, &p20);
            Camera_GetAimDir_8004B8A0(o, o->aim, &p28);
            pc++;
            r = Math_AngleXZ_80046360(p28.vx, p28.vz);
            n2 = a + 0x1000;
            a = (r + n2) % 4096;

            if (o->aim == 0) {
                o->yaw = a;
                o->dist = n;
            }

            o->eye.vx = p20.vx + (rcos(a) * n >> 12);
            o->eye.vy = p20.vy + *pc;
            o->eye.vz = p20.vz + (rsin(a) * n >> 12);
            o->at = p20;
            pc++;
            break;
        case 17:
            a = (*pc++ << 12) / 360;
            n = *pc;
            // volatile: schedules the o->aim load ahead of the *pc load; needed for the byte match
            Camera_GetAimPoint_8004B914(o, *(volatile u8 *)&o->aim, &p30);
            pc++;

            if (o->aim == 0) {
                o->dist = n;
            }

            o->yaw = a;
            o->eye.vx = p30.vx + (rcos(a) * n >> 12);
            o->eye.vy = p30.vy + *pc;
            pc++;
            o->eye.vz = p30.vz + (rsin(a) * n >> 12);
            Camera_GetAimPoint_8004B914(o, o->aim, &o->at);
            break;
        case 5:
            Camera_GetAimPoint_8004B914(o, o->aim, (SVECTOR *)scr);
            break;
        case 2:
            done = 1;
            Camera_Free_800472B0(o->slot);
            break;
        case 19:
            v3 = *pc++;
            o->mode = 5;
            o->duration = v3;
            o->timer = v3;
            done = 1;
            o->orbitSpeed = (*pc++ << 12) / 360;
            o->vel.vx = *pc++;
            o->vel.vy = *pc++;
            break;
        case 18:
            v4 = *pc;
            o->mode = 7;
            o->duration = v4;
            o->timer = v4;
            Camera_GetAimPoint_8004B914(o, o->aim, &p38);
            pc++;
            p38.vx -= o->eye.vx;
            p38.vy -= o->eye.vy;
            p38.vz -= o->eye.vz;
            VectorNormalSS(&p38, &p38);
            o->lookDir = p38;
            a = *pc;
            o->vel.vx = p38.vx * a >> 12;
            o->vel.vy = p38.vy * a >> 12;
            done = 1;
            pc++;
            o->vel.vz = p38.vz * a >> 12;
            break;
        case 23:
            v5 = *pc++;
            done = 1;
            o->duration = v5;
            o->timer = v5;
            o->motionHook = *(u8 *)pc;
            pc++;
            break;
        case 6:
            o->mode = 2;
            v6 = *pc++;
            done = 1;
            o->duration = v6;
            o->timer = v6;
            break;
        case 7:
        case 8:
            v7 = *pc++;
            done = 1;
            o->mode = 3;
            o->duration = v7;
            o->timer = v7;
            break;
        case 9:
            v8 = *pc++;
            o->mode = 1;
            done = 1;
            o->duration = v8;
            o->timer = v8;
            break;
        case 20:
        case 25:
            v9 = *pc;
            o->mode = 8;
            o->duration = v9;
            o->timer = v9;
            pc++;

            if (op != 20) {
                o->mode = 9;
            }

            o->eye.vx = *pc++;
            done = 1;
            o->eye.vy = *pc++;
            o->eye.vz = *pc++;
            o->lookDir.vx = *pc++;
            o->lookDir.vy = *pc++;
            o->lookDir.vz = *pc;
            o->anchor = o->eye;
            pc++;
            break;
        case 24:
            D_800F4670_cameraEye.x = *pc++;
            D_800F4670_cameraEye.y = *pc++;
            D_800F4670_cameraEye.z = *pc++;
            Camera_ResetFollowToEye_80049534();
            break;
        }
    } while (done == 0);

    o->script = pc;
}

void Camera_MoveScripted_8004CA90(CameraActor *o) {
    SVECTOR a;
    SVECTOR b;
    s32 t;
    s16 h;

    o->snap = 0;

    if (o->timer == 0) {
        return;
    }

    if (o->timer > 0) {
        o->timer--;
    }

    if (o->motionHook != 0) {
        Camera_CallMotionHook_8004D8A0(o, o->motionHook);
        return;
    }

    Camera_GetAimPoint_8004B914(o, o->aim, &a);
    b = o->eye;

    switch (o->mode) {
    case 2:
        Camera_GetAimPoint_8004B914(o, o->aim, &b);
        break;
    case 7:
        b.vx += o->vel.vx;
        b.vy += o->vel.vy;
        b.vz += o->vel.vz;
        break;
    case 5:
        b.vx = a.vx + ((rcos(o->yaw) * o->dist) >> 12);
        b.vz = a.vz + ((rsin(o->yaw) * o->dist) >> 12);
        t = o->orbitSpeed + 0x1000;
        o->yaw = (o->yaw + t) % 0x1000;
        b.vy += o->vel.vy;
        o->dist += o->vel.vx;
        break;
    case 8:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.posX - b.vx;
        a.vy = D_800EC2A0_player.posY - h;
        a.vz = D_800EC2A0_player.posZ - b.vz;
        VectorNormalSS(&a, &a);
        b.vx = o->anchor.vx + (D_800EC2A0_player.posX - o->anchor.vx) / 4;
        b.vz = o->anchor.vz + (D_800EC2A0_player.posZ - o->anchor.vz) / 4;
        a.vx = b.vx + (a.vx + o->lookDir.vx) / 2;
        a.vy = b.vy + (a.vy + o->lookDir.vy) / 2;
        a.vz = b.vz + (a.vz + o->lookDir.vz) / 2;
        break;
    case 9:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.posX - b.vx;
        a.vy = D_800EC2A0_player.posY - h;
        a.vz = D_800EC2A0_player.posZ - b.vz;
        VectorNormalSS(&a, &a);
        b = o->anchor;
        a.vx = b.vx + (a.vx + o->lookDir.vx) / 2;
        a.vy = b.vy + (a.vy + o->lookDir.vy) / 2;
        a.vz = b.vz + (a.vz + o->lookDir.vz) / 2;
        o->snap = 1;
        break;
    }

    if (D_800AF211_scriptLookDown != 0) {
        a.vy += 3;
        b.vy -= 6;
    }

    o->at = a;
    o->eye = b;
}

// Starts the zoom-blur afterimage for count frames (D_800AF210_zoomBlurTimer, counted down by Camera_DrawZoomBlur_8004CED4)
void Camera_StartZoomBlur_8004CEC8(u8 count) {
    D_800AF210_zoomBlurTimer = count;
}

// while D_800AF210_zoomBlurTimer counts down: redraws the other frame buffer (clip.y ^ 0x100) as two semi-transparent POLY_FT4 halves enlarged by 32 px on each side, between mask-bit DR_STP packets (0xE6): a zoom-blur afterimage
void Camera_DrawZoomBlur_8004CED4(void) {
    u32 *p;
    u32 *ot;
    u16 y;

    if (D_800AF210_zoomBlurTimer != 0) {
        D_800AF210_zoomBlurTimer--;
        p = D_800EC410_game.prim;
        ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        y = D_800EC410_game.db[D_800EC410_game.bufIdx].draw.clip.y ^ 0x100;

        setlen(p, 2);
        p[1] = 0xE6000000;
        p[2] = 0;
        addPrim(ot, p);
        p += 3;

        setlen(p, 9);
        p[1] = 0x2F000000;
        p[2] = 0xFFE0FFE0;
        p[4] = 0xFFE000C0;
        p[6] = 0x0120FFE0;
        p[8] = 0x012000C0;
        p[3] = 0;
        p[5] = 0xBF | (getTPage(2, 0, 0, y) << 16);
        ((u16 *) p)[14] = 0xFF00;
        ((u16 *) p)[18] = 0xFFBF;
        addPrim(ot, p);
        p += 10;

        setlen(p, 9);
        p[1] = 0x2F000000;
        p[2] = 0xFFE000C0;
        p[4] = 0xFFE001A0;
        p[6] = 0x012000C0;
        p[8] = 0x012001A0;
        p[3] = 0;
        p[5] = 0xBF | (getTPage(2, 0, 192, y) << 16);
        ((u16 *) p)[14] = 0xFF00;
        ((u16 *) p)[18] = 0xFFBF;
        addPrim(ot, p);
        p += 10;

        setlen(p, 2);
        p[1] = 0xE6000001;
        p[2] = 0;
        addPrim(ot, p);
        p += 3;

        D_800EC410_game.prim = p;
    }
}
