/* compiler: ee-gcc2.96-no-strict-aliasing */
static inline float minf(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline float maxf(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" unsigned int RaceDisplayUtil__getScaledColor(unsigned int color, float rgb, float alpha) {
    int r = color & 255, g = (color >> 8) & 255, b = (color >> 16) & 255, a = color >> 24;
    float rf = (float)r, gf = (float)g, bf = (float)b, af = (float)a;

    // Convert all channels before scaling them in place.
    rf *= rgb;
    gf *= rgb;
    bf *= rgb;
    af *= alpha;

    rf = minf(rf, 255.0f);
    gf = minf(gf, 255.0f);
    bf = minf(bf, 255.0f);
    af = minf(af, 255.0f);

    rf = maxf(rf, 0.0f);
    gf = maxf(gf, 0.0f);
    bf = maxf(bf, 0.0f);
    af = maxf(af, 0.0f);

    b = (int)bf;
    g = (int)gf;
    a = (int)af;
    r = (int)rf;
    return ((unsigned int)a << 24) | ((unsigned int)b << 16) | ((unsigned int)g << 8) | (unsigned int)r;
}
