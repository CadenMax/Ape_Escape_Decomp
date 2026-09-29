/* Time-attack rank thresholds for level `index` (< 30): three s16 times at
 * 0x80102408 + index * 16. The results screen ranks a clear time t as Gold if
 * t <= [2], Silver if t <= [1], Bronze if t <= [0], else unranked (seen: 26"24
 * on Raining Lake -> Gold). */
void *TimeAttack_RankTimes_80097F40(unsigned int index)
{
    if (index >= 30) {
        return 0;
    }
    return (void *)((0x80102400 + (index << 4)) | 8);
}
