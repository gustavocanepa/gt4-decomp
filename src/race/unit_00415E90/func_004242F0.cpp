/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inverts the 3x3 matrix 'in'. Returns 0 when its determinant is zero; otherwise writes the adjugate to 'out', scales
 * it by 1/determinant with func_0048D908 and returns 1. m[row][col] reads element v[row + col*N]. */
template<int N> struct Row {
 float *p;
 Row(float *q):p(q){}
 Row(const Row &r):p(r.p){}
 float &operator[](int n) {return p[n*N];}
};
template<int N> struct ConstRow {
 const float *p;
 ConstRow(const float *q):p(q){}
 ConstRow(const ConstRow &r):p(r.p){}
 float operator[](int n) const {return p[n*N];}
};
template<int N> struct Matrix {
 float v[N*N];
 float *data() {return v;}
 float *row(int n) {return data()+n;}
 Row<N> operator[](int n) {return Row<N>(row(n));}
 const float *data() const {return v;}
 const float *row(int n) const {return data()+n;}
 ConstRow<N> operator[](int n) const {return ConstRow<N>(row(n));}
};
typedef Matrix<3> Mat;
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
