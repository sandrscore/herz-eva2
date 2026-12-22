/* Game side: Sony's libvu0 vector routines. */
typedef float Vec[4];
typedef float Mat[4][4];

float sqrtf(float);

void sceVu0CopyVector(Vec d, const Vec s)
{
    for (int i = 0; i < 4; i++)
        ((int *)d)[i] = ((const int *)s)[i];
}

void sceVu0CopyMatrix(Mat d, const Mat s)
{
    for (int i = 0; i < 16; i++)
        ((int *)d)[i] = ((const int *)s)[i];
}

void sceVu0UnitMatrix(Mat m)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m[i][j] = i == j;
}

void sceVu0AddVector(Vec d, const Vec a, const Vec b)
{
    for (int i = 0; i < 4; i++)
        d[i] = a[i] + b[i];
}

void sceVu0MulVector(Vec d, const Vec a, const Vec b)
{
    for (int i = 0; i < 4; i++)
        d[i] = a[i] * b[i];
}

void sceVu0ScaleVector(Vec d, const Vec a, float s)
{
    for (int i = 0; i < 4; i++)
        d[i] = a[i] * s;
}

float sceVu0InnerProduct(const Vec a, const Vec b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void sceVu0OuterProduct(Vec d, const Vec a, const Vec b)
{
    float x = a[1] * b[2] - b[1] * a[2], y = a[2] * b[0] - b[2] * a[0], z = a[0] * b[1] - b[0] * a[1];
    d[0] = x, d[1] = y, d[2] = z, d[3] = 0;
}

void sceVu0Normalize(Vec d, const Vec a)
{
    float n = sqrtf(sceVu0InnerProduct(a, a));
    float q = n == 0 ? 3.4028235e38f : 1.0f / n;        /* the VU has no infinity */
    for (int i = 0; i < 3; i++)
        d[i] = a[i] * q;
    d[3] = 0;
}

void sceVu0ApplyMatrix(Vec d, const Mat m, const Vec v)
{
    Vec r;
    for (int i = 0; i < 4; i++)
        r[i] = m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i] * v[3];
    sceVu0CopyVector(d, r);
}

void sceVu0MulMatrix(Mat d, const Mat a, const Mat b)
{
    Mat r;
    for (int i = 0; i < 4; i++)
        sceVu0ApplyMatrix(r[i], a, b[i]);
    sceVu0CopyMatrix(d, r);
}

void sceVu0TransposeMatrix(Mat d, const Mat a)
{
    Mat r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[i][j] = a[j][i];
    sceVu0CopyMatrix(d, r);
}

/* Inverse of a rotation and translation. */
void sceVu0InversMatrix(Mat d, const Mat a)
{
    Mat r;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            r[i][j] = a[j][i];
        r[i][3] = 0;
    }
    for (int i = 0; i < 3; i++)
        r[3][i] = -(r[0][i] * a[3][0] + r[1][i] * a[3][1] + r[2][i] * a[3][2]);
    r[3][3] = a[3][3];
    sceVu0CopyMatrix(d, r);
}

void sceVu0TransMatrix(Mat d, const Mat a, const Vec t)
{
    if (d != a)
        sceVu0CopyMatrix(d, a);
    for (int i = 0; i < 3; i++)
        d[3][i] = a[3][i] + t[i];
}

/* The library's own sine (a 9th order polynomial) of an angle in -pi to pi. */
static void sine_cosine(float a, float *s, float *c)
{
    static const unsigned table[4] = {0x362e9c14, 0xb94fb21f, 0x3c08873e, 0xbe2aaaa4};
    const float *k = (const float *)table;
    float half = 1.57079637f, x = a < 0 ? half + a : half - a, x2 = x * x;
    float v = x + k[3] * x * x2 + k[2] * x * x2 * x2 + k[1] * x * x2 * x2 * x2 + k[0] * x * x2 * x2 * x2 * x2;
    float w = 1.0f - v * v;
    w = sqrtf(w < 0 ? -w : w);
    *c = v;
    *s = a < 0 ? -w : w;
}

static void rotate(Mat d, const Mat a, float angle, int from, int to)
{
    Mat r;
    float s, c;
    sine_cosine(angle, &s, &c);
    for (int i = 0; i < 4; i++) {
        float x = a[i][from], y = a[i][to];
        sceVu0CopyVector(r[i], a[i]);
        r[i][from] = c * x - s * y;
        r[i][to] = s * x + c * y;
    }
    sceVu0CopyMatrix(d, r);
}

void sceVu0RotMatrixX(Mat d, const Mat a, float angle) { rotate(d, a, angle, 1, 2); }
void sceVu0RotMatrixY(Mat d, const Mat a, float angle) { rotate(d, a, angle, 2, 0); }
void func_00198C90(Mat d, const Mat a, float angle) { rotate(d, a, angle, 0, 1); }

void sceVu0RotMatrix(Mat d, const Mat a, const Vec angles)
{
    float x = angles[0], y = angles[1];
    func_00198C90(d, a, angles[2]);
    sceVu0RotMatrixY(d, d, y);
    sceVu0RotMatrixX(d, d, x);
}
