/* EventCam_IsPlaying_8004D124 - verified byte-identical */
extern short D_800B8DA0_eventCamFramesLeft;

int EventCam_IsPlaying_8004D124(void)
{
    return D_800B8DA0_eventCamFramesLeft != 0;
}
