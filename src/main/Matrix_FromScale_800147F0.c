/* Matrix_FromScale_800147F0 - verified byte-identical */
void Matrix_FromScale_800147F0(unsigned short *in, unsigned short *out) {
    out[0] = in[0];
    out[1] = 0;
    out[2] = 0;
    out[4] = in[1];
    out[3] = 0;
    out[5] = 0;
    out[8] = in[2];
    out[6] = 0;
    out[7] = 0;
}
