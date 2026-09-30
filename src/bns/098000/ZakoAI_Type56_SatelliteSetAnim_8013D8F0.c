typedef struct {
    unsigned short start;
    unsigned short end;
} FrameRange;

typedef struct {
    unsigned char pad0[0x5C];
    unsigned short frame;
    unsigned char pad5E[0x13];
    unsigned char animation;
    unsigned char pad72[2];
    FrameRange *ranges;
} AnimationState;

void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(AnimationState *state, int animation)
{
    state->animation = animation;
    state->frame = state->ranges[state->animation].start;
}
