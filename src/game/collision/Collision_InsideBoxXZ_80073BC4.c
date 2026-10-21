typedef struct {
    short x, y, z;
    short width, height, depth;
} Bounds;

typedef struct { int x, y, z; } Vec;

int Collision_InsideBoxXZ_80073BC4(Vec *p, Bounds *b)
{
    if (p->x <= b->x + b->width &&
        p->x >= b->x - b->width &&
        p->z <= b->z + b->depth &&
        p->z >= b->z - b->depth) {
        return 1;
    }

    return 0;
}
