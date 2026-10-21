#include "ctx.h"

typedef struct {
    u16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    s16 posX;                           // source position X (Sound_CalcPosVolume reads +4 as an SVECTOR)
    s16 posY;                           // source position Y
    s16 posZ;                           // source position Z
    s16 rangeXY;                        // type 0x4000 (any line type but 0x3000): cutoff distance measured in the X-Y plane from (posX, posY - offsetY), i.e. from a line along Z; full volume within 0x800, fading linearly to silent at this distance, silent beyond it
    s16 offsetY;                        // subtracted from posY by the line types
    s16 rangeYZ;                        // type 0x3000: cutoff distance measured in the Y-Z plane from (posY - offsetY, posZ), i.e. from a line along X; full volume within 0x800, fading linearly to silent at this distance, silent beyond it
} Unk80087FB8;

typedef struct {
    s16 volL;                           // left volume scale, 0x1000 = full
    s16 volR;                           // right volume scale
} Unk80087FB8Out;

extern u32 D_800EC310_playerStateFlags;
extern SVECTOR D_800BF748_soundListener;
extern s32 SquareRoot0(s32);

s32 Sound_CalcLoopVolume_80087FB8(Unk80087FB8 *loop, Unk80087FB8Out *out) {
    s32 dist;
    s32 rad;
    s32 valx;
    s32 valz;
    s32 mode;
    s32 h;

    out->volR = 0;
    out->volL = 0;
    mode = (s16)(loop->id & 0xF000);
    h = loop->posY - loop->offsetY;

    if ((D_800EC310_playerStateFlags & 0xF0) == 0xC0) {
        return 0;
    }

    if (mode == 0x3000) {
        dist = SquareRoot0(((s32)D_800BF748_soundListener.vy - h) * ((s32)D_800BF748_soundListener.vy - h) +
                             ((s32)D_800BF748_soundListener.vz - loop->posZ) * ((s32)D_800BF748_soundListener.vz - loop->posZ));
        rad = loop->rangeYZ;
        if (rad < dist) {
            return 0;
        }

        if (dist >= 0x801) {
            valx = ((rad - dist) << 12) / (rad - 0x800);
        } else {
            valx = 0x1000;
        }

        valz = valx;
    } else {
        dist = SquareRoot0(((s32)D_800BF748_soundListener.vy - h) * ((s32)D_800BF748_soundListener.vy - h) +
                             ((s32)D_800BF748_soundListener.vx - loop->posX) * ((s32)D_800BF748_soundListener.vx - loop->posX));
        rad = loop->rangeXY;
        if (rad < dist) {
            return 0;
        }

        if (dist < 0x801) {
            valx = 0x1000;
        } else {
            valx = ((rad - dist) << 12) / (rad - 0x800);
        }

        valz = valx;
    }

    out->volR = valz;
    out->volL = valx;

    if (valz < 8 && valx < 8) {
        return 0;
    }

    return 1;
}
