/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inverse kinematics of a six-legged motion platform: builds the rotation matrix of the pose
   (three angles, sines func_0059C5C0 and cosines func_0059CE48), and for each leg takes the
   distance (square root func_0059D318) between its fixed point and its rotated, translated moving
   point minus the rest length, keeps it in the history table that func_00557728 later shifts, and
   stores the smoothed command; the six commands are then scaled to integers for the "G ..."
   message. The double constants have float precision in the original. */
double func_0059C5C0(double);
double func_0059CE48(double);
double func_0059D318(double);

double fabs(double);
struct Pose { double x, y, z, a, b, c; };
struct Vec3 { double x, y, z; };
struct Sub {
    char pad[0x80];
    struct Vec3 base[6];
    struct Vec3 top[6];
    double hist[4][6];
};
struct Platform {
    int id;
    struct Sub s;
};

void func_005570E0(struct Platform *p0, struct Pose *in, int *out) {
    double m[3][3];
    double x = in->x, y = in->y, z = in->z;
    double sa, sb, sc, ca, cb, cc;
    int i;
    

    sa = func_0059C5C0(in->a);
    sb = func_0059C5C0(in->b);
    sc = func_0059C5C0(in->c);
    ca = func_0059CE48(in->a);
    cb = func_0059CE48(in->b);
    cc = func_0059CE48(in->c);
    m[0][0] = sa * sc;
    m[1][0] = sa * cc;
    m[2][0] = -ca;
    m[0][1] = cb * ca * sc - sb * cc;
    m[1][1] = cb * ca * cc + sb * sc;
    m[2][1] = cb * sa;
    m[0][2] = sb * ca * sc + cb * cc;
    m[1][2] = sb * ca * cc - cb * sc;
    m[2][2] = sb * sa;
    for (i = 0; i < 6; i++) {
        double bx = p0->s.base[i].x, by = p0->s.base[i].y, bz = p0->s.base[i].z;
        double t, sum, prev, len, d, cur;
        t = p0->s.top[i].x - (bx * m[0][0] + by * m[0][1] + bz * m[0][2] + x);
        sum = t * t;
        t = p0->s.top[i].y - (bx * m[1][0] + by * m[1][1] + bz * m[1][2] + y);
        sum += t * t;
        t = p0->s.top[i].z - (bx * m[2][0] + by * m[2][1] + bz * m[2][2] + z);
        sum += t * t;
        prev = p0->s.hist[0][i];
        len = func_0059D318(sum) - 0x1.22f368p+9;
        p0->s.hist[2][i] = len;
        d = len - prev;
        cur = p0->s.hist[1][i];
        t = (len + prev) * 0.5;
        if ((d >= 0 && cur >= 50.0) || (d <= 0 && cur <= -50.0)) {
            p0->s.hist[3][i] = t + (fabs(cur) - 50.0) * 0x1.70a3d6p-4 * (cur - t);
        } else {
            p0->s.hist[3][i] = t;
        }
    }
    out[0] = (int)((p0->s.hist[3][4] + 68.0) * 0x1.6b3332p+4);
    out[1] = (int)((p0->s.hist[3][3] + 68.0) * 0x1.6b3332p+4);
    out[2] = (int)((p0->s.hist[3][2] + 68.0) * 0x1.6b3332p+4);
    out[3] = (int)((p0->s.hist[3][1] + 68.0) * 0x1.6b3332p+4);
    out[4] = (int)((p0->s.hist[3][0] + 68.0) * 0x1.6b3332p+4);
    out[5] = (int)((p0->s.hist[3][5] + 68.0) * 0x1.6b3332p+4);
}
