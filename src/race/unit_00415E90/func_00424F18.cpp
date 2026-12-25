/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inverts the affine matrix 'in' (3x3 part plus a translation in column 3, last row 0 0 0 1). Returns 0 when the
 * determinant of the 3x3 part is zero; otherwise writes the inverse to 'out' (adjugate / determinant, translation
 * -(inverse * t), last row 0 0 0 1) and returns 1. m[row][col] reads element v[row + col*4]. */
struct ConstRow {
 const float *p;
 ConstRow(const float *q):p(q){}
 ConstRow(const ConstRow &r):p(r.p){}
 float operator[](int n) const {return p[n*4];}
};
struct Mat {
 float v[16];
 ConstRow operator[](int n) const {return ConstRow(v+n);}
};
extern "C" int func_00424F18(const Mat *in, Mat *out) {
 const float &a00=(*in)[0][0],&a01=(*in)[0][1],&a02=(*in)[0][2],&a03=(*in)[0][3];
 const float &a10=(*in)[1][0],&a11=(*in)[1][1],&a12=(*in)[1][2],&a13=(*in)[1][3];
 const float &a20=(*in)[2][0],&a21=(*in)[2][1],&a22=(*in)[2][2],&a23=(*in)[2][3];
 float m12_21=a12*a21;
 float m11_22=a11*a22;
 float m02_21=a02*a21;
 float m01_22=a01*a22;
 float m02_11=a02*a11;
 float m01_12=a01*a12;
 float m12_20=a12*a20;
 float m10_22=a10*a22;
 float m02_20=a02*a20;
 float m00_22=a00*a22;
 float m02_10=a02*a10;
 float m00_12=a00*a12;
 float m11_20=a11*a20;
 float m10_21=a10*a21;
 float m01_20=a01*a20;
 float m00_21=a00*a21;
 float m01_10=a01*a10;
 float m00_11=a00*a11;
 float d=-m02_11*a20+m01_12*a20+m02_10*a21-m00_12*a21-m01_10*a22+m00_11*a22;
 if (d==0.0f) return 0;
 d=1.0f/d;
 float b00=(m11_22-m12_21)*d;
 float b01=(m02_21-m01_22)*d;
 float b02=(m01_12-m02_11)*d;
 float b10=(m12_20-m10_22)*d;
 float b11=(m00_22-m02_20)*d;
 float b12=(m02_10-m00_12)*d;
 float b20=(m10_21-m11_20)*d;
 float b21=(m01_20-m00_21)*d;
 float b22=(m00_11-m01_10)*d;
 float b03=-a03*b00-a13*b01-a23*b02;
 float b13=-a03*b10-a13*b11-a23*b12;
 float b23=-a03*b20-a13*b21-a23*b22;
 out->v[0]=b00;
 out->v[4]=b01;
 out->v[8]=b02;
 out->v[12]=b03;
 out->v[1]=b10;
 out->v[5]=b11;
 out->v[9]=b12;
 out->v[13]=b13;
 out->v[2]=b20;
 out->v[6]=b21;
 out->v[10]=b22;
 out->v[14]=b23;
 out->v[3]=0;
 out->v[7]=0;
 out->v[11]=0;
 out->v[15]=1;
 return 1;
}
