int Math_Quadrant_80014160(int x, int y)
{
    int result;

    if (x <= 0) {
        result = 1;

        if (y <= 0) {
            result = 2;
        }
    } else {
        result = 0;

        if (y < 0) {
            result = 3;
        }
    }

    return result;
}
