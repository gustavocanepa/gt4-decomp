/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (extra inline layers (row(), at(), Row copy constructor, empty destructor) that move cse flush points). Rewritten naturally it is 126 of 127 instructions off. Not part of the build. */
/* Inverts a 3x3 matrix: returns 0 when the determinant is zero, otherwise writes the adjugate to 'out' and scales it by
 * 1/det with func_0048D908 and returns 1. Elements are reached through row proxies in the style of func_00424648
 * (Row for the output, ConstRow for the input); the extra inline layers (row(), at(), the Row constructor) move cse's
 * hash-table flush to the same point as in the original, which decides the registers holding the 4/8 offsets. */
struct Row {
 float *p;
 Row(float *q, int n):p(q+n){}
 Row(const Row &r):p(r.p){}
 ~Row(){}
 float &at(int n){return p[n*3];}
 float &operator[](int n){return at(n);}
};
struct ConstRow {
 const float *p;
 ConstRow(const float *q, int n):p(q+n){}
 ConstRow(const ConstRow &r):p(r.p){}
 float at(int n) const {return p[n*3];}
 float operator[](int n) const {return at(n);}
};
struct Mat {
 float v[9];
 Row row(int n){return Row(v,n);}
 Row operator[](int n){return row(n);}
 ConstRow row(int n) const {return ConstRow(v,n);}
 ConstRow operator[](int n) const {return row(n);}
};
extern "C" void func_0048D908(Mat *a, float s);
static inline int iszero(float f) { int r=1; if (f!=0.0f) r=0; return r; }
extern "C" int func_004242F0(const Mat *in, Mat *out) {
 float d=-(*in)[0][2]*(*in)[1][1]*(*in)[2][0]+(*in)[0][1]*(*in)[1][2]*(*in)[2][0]+(*in)[0][2]*(*in)[1][0]*(*in)[2][1]-(*in)[0][0]*(*in)[1][2]*(*in)[2][1]-(*in)[0][1]*(*in)[1][0]*(*in)[2][2]+(*in)[0][0]*(*in)[1][1]*(*in)[2][2];
 if (iszero(d)) return 0;
 (*out)[0][0]=-(*in)[1][2]*(*in)[2][1]+(*in)[1][1]*(*in)[2][2];
 (*out)[0][1]=(*in)[0][2]*(*in)[2][1]-(*in)[0][1]*(*in)[2][2];
 (*out)[0][2]=-(*in)[0][2]*(*in)[1][1]+(*in)[0][1]*(*in)[1][2];
 (*out)[1][0]=(*in)[1][2]*(*in)[2][0]-(*in)[1][0]*(*in)[2][2];
 (*out)[1][1]=-(*in)[0][2]*(*in)[2][0]+(*in)[0][0]*(*in)[2][2];
 (*out)[1][2]=(*in)[0][2]*(*in)[1][0]-(*in)[0][0]*(*in)[1][2];
 (*out)[2][0]=-(*in)[1][1]*(*in)[2][0]+(*in)[1][0]*(*in)[2][1];
 (*out)[2][1]=(*in)[0][1]*(*in)[2][0]-(*in)[0][0]*(*in)[2][1];
 (*out)[2][2]=-(*in)[0][1]*(*in)[1][0]+(*in)[0][0]*(*in)[1][1];
 func_0048D908(out,1.0f/d);
 return 1;
}
