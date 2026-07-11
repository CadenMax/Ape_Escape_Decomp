/* func_8002BC1C - verified byte-identical */
typedef unsigned char u8;

typedef struct {
    u8 pad[0x37];
    u8 b37;
    u8 b38;
} S_8002BC1C;

void func_8002BC1C(S_8002BC1C *a0) {
    u8 v = a0->b37;
    a0->b37 = 0;
    a0->b38 = v;
}
