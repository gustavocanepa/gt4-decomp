/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Pushes a new entry on the render context's transform stack (rect, 3x3 matrix, opacity),
 * either from the object's absolute window rect (type 3) or relative to the previous entry,
 * then applies the object's own transform, multiplies the opacity and notifies the listener.
 * Mat's member order follows Transform::set in mEnterEvent__structor_0.cpp. Names are placeholders. */
struct Rect {
    float x, y, w, h;
};

struct Mat {
    float m[9];
    void set(float a, float d, float g, float b, float e, float h, float c, float f, float i)
    {
        m[0] = a; m[3] = d; m[6] = g;
        m[1] = b; m[4] = e; m[7] = h;
        m[2] = c; m[5] = f; m[8] = i;
    }
    Mat &operator=(const Mat &o)
    {
        if (this != &o) {
            m[0] = o.m[0]; m[3] = o.m[3]; m[6] = o.m[6];
            m[1] = o.m[1]; m[4] = o.m[4]; m[7] = o.m[7];
            m[2] = o.m[2]; m[5] = o.m[5]; m[8] = o.m[8];
        }
        return *this;
    }
    void identity() { set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f); }
    void translate(float x, float y)
    {
        m[6] = m[0] * x + m[3] * y + m[6];
        m[7] = m[1] * x + m[4] * y + m[7];
    }
};

struct Entry {
    Rect rect;
    Mat mat;
    float alpha;
};

struct Node {
    char pad[0x10];
    Mat mat;
};

struct NodeRef {
    Node *p;
    int pad[3];
    Node *operator->() { return p; }
};

struct Screen {
    char pad0[0x720];
    Entry stack[100];
    int depth;
    char pad1D04[0x3C];
    int f1D40;
    int f1D44;
    int f1D48;
};

extern "C" int func_00267698(void *obj);
extern "C" void func_0025BAA0(void *obj, float *x, float *y, float *w, float *h);
extern "C" void func_0025B500(void *obj, float *x, float *y, float *w, float *h);
extern "C" int func_002677C0(void *obj);
extern "C" void func_00267808(NodeRef *r, void *obj);
extern "C" void func_004896D0(Mat *m, const Mat *n);
extern "C" void func_0024B248(NodeRef *r, int flags);
extern "C" float func_00267DB0(void *obj);
extern "C" int func_00265D98(void *obj);
extern "C" void *func_0025C2A0(void *obj);
extern "C" void *func_00266590(void *p);
extern "C" void func_002665A0(void *obj, void *p);
extern "C" void func_002311D0(Screen *self, void *obj);
extern "C" void func_002318C0(Screen *self, void *obj);

extern "C" void func_00231508(Screen *self, void *obj)
{
    self->depth++;
    Entry &prev = self->stack[self->depth - 1];
    Entry &cur = self->stack[self->depth];
    if (func_00267698(obj) == 3) {
        float x, y, w, h;
        func_0025BAA0(obj, &x, &y, &w, &h);
        cur.rect.x = x;
        cur.rect.y = y;
        cur.rect.w = w;
        cur.rect.h = h;
        cur.mat.identity();
        cur.mat.translate(x, y);
    } else {
        float x, y, w, h;
        func_0025B500(obj, &x, &y, &w, &h);
        cur.rect.x = x + prev.rect.x;
        cur.rect.y = y + prev.rect.y;
        cur.rect.w = w;
        cur.rect.h = h;
        cur.mat = prev.mat;
        cur.mat.translate(x, y);
    }
    if (func_002677C0(obj)) {
        NodeRef n;
        func_00267808(&n, obj);
        func_004896D0(&cur.mat, &n->mat);
        func_0024B248(&n, 2);
    }
    cur.alpha = prev.alpha * func_00267DB0(obj);
    if (func_00265D98(obj))
        func_002665A0(obj, func_00266590(func_0025C2A0(obj)));
    if (self->f1D48 && !self->f1D40)
        func_002311D0(self, obj);
    func_002318C0(self, obj);
}
