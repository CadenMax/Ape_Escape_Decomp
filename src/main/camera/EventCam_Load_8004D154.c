#include "ctx.h"
#include "camera.h"

extern EventCam D_800B8D80_eventCam;
extern void func_8002FCE0(SVECTOR *, MATRIX *);

void EventCam_Load_8004D154(EventCamEntry *src) {
    SVECTOR dir;
    MATRIX mat;
    SVECTOR *p0;
    SVECTOR *p1;
    SVECTOR *p2;
    s32 n;

    n = src->frames;
    if (n == 0) {
        n = 1;
    }
    D_800B8D80_eventCam.framesLeft = n + 1;
    D_800B8D80_eventCam.eye = src->eye;
    p0 = &D_800B8D80_eventCam.eyeStep;
    p0->vx = (src->endX - D_800B8D80_eventCam.eye.vx) / n;
    p0->vy = (src->endY - D_800B8D80_eventCam.eye.vy) / n;
    p0->vz = (src->endZ - D_800B8D80_eventCam.eye.vz) / n;

    func_8002FCE0((SVECTOR *)src->angles, &mat);
    p1 = &D_800B8D80_eventCam.dir;
    p1->vx = mat.m[0][2];
    p1->vy = mat.m[1][2];
    p1->vz = mat.m[2][2];

    func_8002FCE0((SVECTOR *)src->endAngles, &mat);
    dir.vx = mat.m[0][2];
    dir.vy = mat.m[1][2];
    dir.vz = mat.m[2][2];
    p2 = &D_800B8D80_eventCam.dirStep;
    p2->vx = (dir.vx - D_800B8D80_eventCam.dir.vx) / n;
    p2->vy = (dir.vy - D_800B8D80_eventCam.dir.vy) / n;
    p2->vz = (dir.vz - D_800B8D80_eventCam.dir.vz) / n;
    D_800B8D80_eventCam.next = src->next;
    D_800B8D80_eventCam.fade = 4;
}
