#include "ctx.h"
#include "gadget.h"

typedef struct {
    s32 a;
    s32 b;
} __attribute__((packed)) UnalignedPair;

typedef struct {
    u8 pad[0x60];
    UnalignedPair dir;                  // Player.dir
} StructEC2A0;

// u.radar.dir, copied as an unaligned pair of words
typedef struct {
    u8 pad0[4];
    UnalignedPair dir;
} RadarDir;

extern StructEC2A0 D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;

void Radar_ResetGadget_80099E00(void) {
    ((RadarDir *)&D_800F51E0_gadgets)->dir = D_800EC2A0_player.dir;
    D_800F51E0_gadgets.u.radar.unkC = 0;
    D_800F51E0_gadgets.u.radar.unk10 = 0;
    D_800F51E0_gadgets.u.radar.voiceSearch = -1;
    D_800F51E0_gadgets.u.radar.voiceSignal = -1;
    D_800F51E0_gadgets.u.radar.target = 0;
    D_800F51E0_gadgets.u.radar.hasTarget = 0;
}
