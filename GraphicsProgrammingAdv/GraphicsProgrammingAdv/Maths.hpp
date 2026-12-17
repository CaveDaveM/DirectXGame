#pragma once

#define _USE_MATH_DEFINES   
#include <cmath>
#include <algorithm>        
#include <complex>
#include <iostream>
#include <vector>

#define SQ(x) ((x) * (x))

class Vec4;

template <typename T>
static T lerp(const T a, const T b, float t)
{
    return a * (1.0f - t) + (b * t);
}

class Vec3
{
public:
    union
    {
        float v[3];
        struct { float x, y, z; };
    };

    Vec3() { x = 0; y = 0; z = 0; }
    Vec3(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }

    Vec3 operator+(const Vec3& p) const { return Vec3(x + p.x, y + p.y, z + p.z); }
    Vec3 operator-(const Vec3& p) const { return Vec3(x - p.x, y - p.y, z - p.z); }
    Vec3 operator*(const Vec3& p) const { return Vec3(x * p.x, y * p.y, z * p.z); }
    Vec3 operator/(const Vec3& p) const { return Vec3(x / p.x, y / p.y, z / p.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator/(float s) const { return Vec3(x / s, y / s, z / s); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }

    Vec3& operator+=(const Vec3& p) { x += p.x; y += p.y; z += p.z; return *this; }
    Vec3& operator-=(const Vec3& p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
    Vec3& operator*=(const Vec3& p) { x *= p.x; y *= p.y; z *= p.z; return *this; }
    Vec3& operator/=(const Vec3& p) { x /= p.x; y /= p.y; z /= p.z; return *this; }
    Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    Vec3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }

    float lengthSq() const { return SQ(x) + SQ(y) + SQ(z); }
    float length() const { return sqrtf(lengthSq()); }

    Vec3 normalize() const
    {
        float len = length();
        if (len == 0) return Vec3();   
        return *this / len;
    }

    float normalize_GetLength()
    {
        float len = length();
        if (len > 0) *this /= len;
        return len;
    }

    /*float Max() const { return std::max(x, std::max(y, z)); }
    float Min() const { return std::min(x, std::min(y, z)); }*/
};

inline Vec3 operator*(float s, const Vec3& v) { return v * s; }

inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

inline Vec3 Cross(const Vec3& a, const Vec3& b)
{
    return Vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}

/*inline Vec3 Max(const Vec3& a, const Vec3& b) { return Vec3(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)); }
inline Vec3 Min(const Vec3& a, const Vec3& b) { return Vec3(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)); }*/

inline float AngleBetween(const Vec3& a, const Vec3& b)
{
    float c = Dot(a, b) / (a.length() * b.length());
   // return acosf(std::max(-1.0f, std::min(1.0f, c)));   // clamp: rounding can push c past 1
}

inline std::ostream& operator<<(std::ostream& os, const Vec3& v)
{
    return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
}



class Matrix
{
public:
    union
    {
        float a[4][4];
        float m[16];
    };

    Vec4 mul(const Vec4& v) const; 
    Matrix() { identity(); }

    Matrix(float m00, float m01, float m02, float m03,
           float m10, float m11, float m12, float m13,
           float m20, float m21, float m22, float m23,
           float m30, float m31, float m32, float m33)
    {
        m[0]  = m00; m[1]  = m01; m[2]  = m02; m[3]  = m03;
        m[4]  = m10; m[5]  = m11; m[6]  = m12; m[7]  = m13;
        m[8]  = m20; m[9]  = m21; m[10] = m22; m[11] = m23;
        m[12] = m30; m[13] = m31; m[14] = m32; m[15] = m33;
    }

    void identity()
    {
        for (int i = 0; i < 16; i++) m[i] = 0;
        m[0] = m[5] = m[10] = m[15] = 1;
    }

    float& operator[](int index) { return m[index]; }
    float operator[](int index) const { return m[index]; }

    /*Vec4 mul(const Vec4& v) const
    {
        return Vec4(v.x * m[0]  + v.y * m[1]  + v.z * m[2]  + v.w * m[3],
                    v.x * m[4]  + v.y * m[5]  + v.z * m[6]  + v.w * m[7],
                    v.x * m[8]  + v.y * m[9]  + v.z * m[10] + v.w * m[11],
                    v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]);
    }*/

    // Position (w = 1): translation applies
    Vec3 mulPoint(const Vec3& v) const
    {
        return Vec3(v.x * m[0] + v.y * m[1] + v.z * m[2]  + m[3],
                    v.x * m[4] + v.y * m[5] + v.z * m[6]  + m[7],
                    v.x * m[8] + v.y * m[9] + v.z * m[10] + m[11]);
    }

    // Direction (w = 0): translation ignored
    Vec3 mulVec(const Vec3& v) const
    {
        return Vec3(v.x * m[0] + v.y * m[1] + v.z * m[2],
                    v.x * m[4] + v.y * m[5] + v.z * m[6],
                    v.x * m[8] + v.y * m[9] + v.z * m[10]);
    }

    // C[i][j] = sum over k of A[i][k] * B[k][j]
    Matrix mul(const Matrix& b) const
    {
        Matrix ret;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            {
                ret.a[i][j] = 0;   // Matrix() starts as identity, so reset first
                for (int k = 0; k < 4; k++)
                    ret.a[i][j] += a[i][k] * b.a[k][j];
            }
        return ret;
    }

    Matrix operator*(const Matrix& b) const { return mul(b); }

    Matrix transpose() const
    {
        Matrix t;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                t.a[i][j] = a[j][i];
        return t;
    }

    // Cofactor expansion along the first row
    float determinant() const
    {
        float det = 0;
        for (int j = 0; j < 4; j++)
        {
            float sign = (j % 2 == 0) ? 1.0f : -1.0f;
            det += a[0][j] * sign * minor(0, j);
        }
        return det;
    }

    // Determinant of the 3x3 left after removing 'row' and 'col'
    float minor(int row, int col) const
    {
        float s[9];
        int n = 0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (i != row && j != col) s[n++] = a[i][j];
        return s[0] * (s[4] * s[8] - s[5] * s[7])
             - s[1] * (s[3] * s[8] - s[5] * s[6])
             + s[2] * (s[3] * s[7] - s[4] * s[6]);
    }

    // Closed-form adjugate method (from the slides)
    Matrix invert() const
    {
        Matrix inv;
        inv[0]  =  m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
        inv[4]  = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
        inv[8]  =  m[4] * m[9]  * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
        inv[12] = -m[4] * m[9]  * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
        inv[1]  = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
        inv[5]  =  m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
        inv[9]  = -m[0] * m[9]  * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
        inv[13] =  m[0] * m[9]  * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
        inv[2]  =  m[1] * m[6]  * m[15] - m[1] * m[7]  * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7]  - m[13] * m[3] * m[6];
        inv[6]  = -m[0] * m[6]  * m[15] + m[0] * m[7]  * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7]  + m[12] * m[3] * m[6];
        inv[10] =  m[0] * m[5]  * m[15] - m[0] * m[7]  * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7]  - m[12] * m[3] * m[5];
        inv[14] = -m[0] * m[5]  * m[14] + m[0] * m[6]  * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6]  + m[12] * m[2] * m[5];
        inv[3]  = -m[1] * m[6]  * m[11] + m[1] * m[7]  * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9]  * m[2] * m[7]  + m[9]  * m[3] * m[6];
        inv[7]  =  m[0] * m[6]  * m[11] - m[0] * m[7]  * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8]  * m[2] * m[7]  - m[8]  * m[3] * m[6];
        inv[11] = -m[0] * m[5]  * m[11] + m[0] * m[7]  * m[9]  + m[4] * m[1] * m[11] - m[4] * m[3] * m[9]  - m[8]  * m[1] * m[7]  + m[8]  * m[3] * m[5];
        inv[15] =  m[0] * m[5]  * m[10] - m[0] * m[6]  * m[9]  - m[4] * m[1] * m[10] + m[4] * m[2] * m[9]  + m[8]  * m[1] * m[6]  - m[8]  * m[2] * m[5];

        float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
        if (det == 0) return Matrix();   // no inverse exists
        for (int i = 0; i < 16; i++)
            inv[i] /= det;
        return inv;
    }
    
    static Matrix PerspectiveMatrix(float fov, float aspect, float nearZ, float farZ)
    {
        float t = std::tan(fov * 0.5f);
        Matrix M;                                       // starts as identity
        M.a[0][0] = 1.0f / (aspect * t);                // was: aspect * t
        M.a[1][1] = 1.0f / t;                           // was: t
        M.a[2][2] = farZ / (farZ - nearZ);
        M.a[2][3] = -(farZ * nearZ) / (farZ - nearZ);   // row 2, col 3 (was in [3][2])
        M.a[3][2] = 1.0f;                               // w = z
        M.a[3][3] = 0.0f;                               // clear the identity's 1
        return M;
    }

    // View matrix: camera at 'from' looking at 'to'. Camera looks down +z (matches PerspectiveMatrix).
    static Matrix lookAt(const Vec3& from, const Vec3& to, const Vec3& up)
    {
        Vec3 dir = (to - from).normalize();          // camera forward (z)
        Vec3 right = Cross(up, dir).normalize();     // camera right   (x)
        Vec3 u = Cross(dir, right);                  // camera up      (y)

        Matrix M;                                    // identity
        M.a[0][0] = right.x; M.a[0][1] = right.y; M.a[0][2] = right.z; M.a[0][3] = -Dot(right, from);
        M.a[1][0] = u.x;     M.a[1][1] = u.y;     M.a[1][2] = u.z;     M.a[1][3] = -Dot(u, from);
        M.a[2][0] = dir.x;   M.a[2][1] = dir.y;   M.a[2][2] = dir.z;   M.a[2][3] = -Dot(dir, from);
        return M;
    }

    static Matrix translation(const Vec3& t)
    {
        Matrix r;
        r[3] = t.x; r[7] = t.y; r[11] = t.z;
        return r;
    }
    
    static void zeroTranslation(Matrix& t)
    {
        t[3] = 0; t[7] = 0; t[11] = 0;
    }

    static Matrix scaling(const Vec3& s)
    {
        Matrix r;
        r[0] = s.x; r[5] = s.y; r[10] = s.z;
        return r;
    }

    static Matrix rotateX(float theta)
    {
        float c = cosf(theta), s = sinf(theta);
        Matrix r;
        r[5] = c; r[6] = -s;
        r[9] = s; r[10] = c;
        return r;
    }

    static Matrix rotateY(float theta)
    {
        float c = cosf(theta), s = sinf(theta);
        Matrix r;
        r[0] = c;  r[2] = s;
        r[8] = -s; r[10] = c;
        return r;
    }

    static Matrix rotateZ(float theta)
    {
        float c = cosf(theta), s = sinf(theta);
        Matrix r;
        r[0] = c; r[1] = -s;
        r[4] = s; r[5] = c;
        return r;
    }
    
    static Matrix rotate(const Vec3& angles)
    {
        Matrix rx = rotateX(angles.x);
        Matrix ry = rotateY(angles.y);
        Matrix rz = rotateZ(angles.z);
        return rz * ry * rx; // applies X, then Y, then Z
    }
    
    static Vec3 forwardVector(const Vec3& dir)
    {
        Vec3 locDir = dir.normalize();
        locDir = -locDir; // for some reason the model is back to front 
        
        float yaw = atan2f(locDir.x, locDir.z);
        float clampedYaw = std::clamp(locDir.y, -1.0f, 1.0f);
        float pitch = asinf(-clampedYaw);
        
        locDir.x = pitch;
        locDir.y = yaw;
        locDir.z = 0.0f;
        return locDir;
    }
};
class Vec4
{
public:
    
    
    union
    {
        float v[4];
        struct { float x, y, z, w; };
    };

    Vec4() { x = 0; y = 0; z = 0; w = 0; }
    Vec4(float _x, float _y, float _z, float _w) { x = _x; y = _y; z = _z; w = _w; }
    Vec4(const Vec3& p, float _w) { x = p.x; y = p.y; z = p.z; w = _w; }

    Vec4 operator+(const Vec4& p) const { return Vec4(x + p.x, y + p.y, z + p.z, w + p.w); }
    Vec4 operator-(const Vec4& p) const { return Vec4(x - p.x, y - p.y, z - p.z, w - p.w); }
    Vec4 operator*(float s) const { return Vec4(x * s, y * s, z * s, w * s); }

    Vec4 project() const { return Vec4(x / w, y / w, z / w, 1 / w); }
    
    
    bool ConvertToScreen(const Matrix& proj, float width, float height, Vec4& screen) const
    {
        Vec4 clip = proj.mul(*this);
        if (clip.w <= 0.0f) return false;           // behind the camera

        Vec4 ndc = clip.project();                  // x,y in [-1,1], z in [0,1], w = 1/w
        if (ndc.z < 0.0f || ndc.z > 1.0f) return false; // outside near/far

        screen.x = (ndc.x + 1.0f) * 0.5f * width;
        screen.y = (1.0f - ndc.y) * 0.5f * height;  // flip: screen y goes down
        screen.z = ndc.z;                            // depth buffer value
        screen.w = ndc.w;                            // 1/w, for perspective-correct interpolation later
        return true;
    }
    
};
    inline Vec4 Matrix::mul(const Vec4& v) const
    {
        return Vec4(v.x * m[0]  + v.y * m[1]  + v.z * m[2]  + v.w * m[3],
                    v.x * m[4]  + v.y * m[5]  + v.z * m[6]  + v.w * m[7],
                    v.x * m[8]  + v.y * m[9]  + v.z * m[10] + v.w * m[11],
                    v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]);
    }



// ---------------------------------------------------------------------------
// Spherical coordinates (theta from the up axis, phi around it)
// ---------------------------------------------------------------------------
/*class SphericalCoordinates
{
public:
    float theta, phi, r;

    SphericalCoordinates(float _theta = 0, float _phi = 0, float _r = 1) : theta(_theta), phi(_phi), r(_r) {}

    // z-up (shading). Assumes a unit vector.
    static SphericalCoordinates fromZUp(const Vec3& d)
    {
        float phi = atan2f(d.y, d.x);
        if (phi < 0) phi += 2 * (float)M_PI;   // keep phi in [0, 2pi]
        return SphericalCoordinates(acosf(d.z), phi);
    }

    Vec3 toZUp() const
    {
        return Vec3(r * sinf(theta) * cosf(phi), r * sinf(theta) * sinf(phi), r * cosf(theta));
    }

    // y-up (cameras). Assumes a unit vector.
    static SphericalCoordinates fromYUp(const Vec3& d)
    {
        float phi = atan2f(d.z, d.x);
        if (phi < 0) phi += 2 * (float)M_PI;
        return SphericalCoordinates(acosf(d.y), phi);
    }

    Vec3 toYUp() const
    {
        return Vec3(r * sinf(theta) * cosf(phi), r * cosf(theta), r * sinf(theta) * sinf(phi));
    }
};*/

// ---------------------------------------------------------------------------
// Quaternion: q = d + a*i + b*j + c*k
// ---------------------------------------------------------------------------
class Quaternion
{
public:
    union
    {
        struct { float a, b, c, d; };
        float q[4];
    };

    Quaternion() { a = 0; b = 0; c = 0; d = 1; }   // no rotation
    Quaternion(float _a, float _b, float _c, float _d) { a = _a; b = _b; c = _c; d = _d; }

    static Quaternion fromAxisAngle(const Vec3& axis, float theta)
    {
        Vec3 n = axis.normalize();
        float s = sinf(theta / 2);
        return Quaternion(n.x * s, n.y * s, n.z * s, cosf(theta / 2));
    }

    float magnitude() const { return sqrtf(a * a + b * b + c * c + d * d); }
    Quaternion normalize() const { return *this * (1.0f / magnitude()); }
    Quaternion conjugate() const { return Quaternion(-a, -b, -c, d); }

    // q* / |q|^2  (the slide's |q| should be squared)
    Quaternion inverse() const { return conjugate() * (1.0f / (a * a + b * b + c * c + d * d)); }

    float dot(const Quaternion& o) const { return a * o.a + b * o.b + c * o.c + d * o.d; }

    Quaternion operator*(float s) const { return Quaternion(a * s, b * s, c * s, d * s); }
    Quaternion operator+(const Quaternion& o) const { return Quaternion(a + o.a, b + o.b, c + o.c, d + o.d); }
    Quaternion operator-() const { return Quaternion(-a, -b, -c, -d); }

    // (q1 * q2) applies q2 first, then q1
    Quaternion operator*(const Quaternion& o) const
    {
        return Quaternion(d * o.a + a * o.d + b * o.c - c * o.b,
                          d * o.b - a * o.c + b * o.d + c * o.a,
                          d * o.c + a * o.b - b * o.a + c * o.d,
                          d * o.d - a * o.a - b * o.b - c * o.c);
    }

    // p' = q * p * q*
    Vec3 rotate(const Vec3& p) const
    {
        Quaternion r = *this * Quaternion(p.x, p.y, p.z, 0) * conjugate();
        return Vec3(r.a, r.b, r.c);
    }

    static Quaternion slerp(const Quaternion& q1, Quaternion q2, float t)
    {
        float cosTheta = q1.dot(q2);
        if (cosTheta < 0)              // take the shortest path
        {
            q2 = -q2;
            cosTheta = -cosTheta;
        }
        if (cosTheta > 0.9995f)        // nearly the same: sin(theta) ~ 0, so just lerp
            return (q1 * (1 - t) + q2 * t).normalize();

        float theta = acosf(cosTheta);
        float sinTheta = sinf(theta);
        return q1 * (sinf(theta * (1 - t)) / sinTheta) + q2 * (sinf(theta * t) / sinTheta);
    }

    Matrix toMatrix() const
    {
        float aa = a * a, ab = a * b, ac = a * c;
        float bb = b * b, bc = b * c, cc = c * c;
        float da = d * a, db = d * b, dc = d * c;
        Matrix mat;
        mat[0] = 1 - 2 * (bb + cc); mat[1] = 2 * (ab - dc);     mat[2] = 2 * (ac + db);
        mat[4] = 2 * (ab + dc);     mat[5] = 1 - 2 * (aa + cc); mat[6] = 2 * (bc - da);
        mat[8] = 2 * (ac - db);     mat[9] = 2 * (bc + da);     mat[10] = 1 - 2 * (aa + bb);
        return mat;
    }
};

// ---------------------------------------------------------------------------
// Shading frame (z-up), built from one vector with Gram-Schmidt
// ---------------------------------------------------------------------------
class ShadingFrame
{
public:
    Vec3 u, v, n;

    ShadingFrame(const Vec3& normal)
    {
        n = normal.normalize();
        // Pick an axis that isn't (nearly) parallel to n.
        // Testing |n.x| is safer than the slide's n != (1,0,0), which fails for n = (-1,0,0).
        Vec3 helper = (fabsf(n.x) > 0.9f) ? Vec3(0, 1, 0) : Vec3(1, 0, 0);
        u = Cross(n, helper).normalize();
        v = Cross(n, u);
    }

    // World -> local: multiply by F^T (inverse = transpose), i.e. three dot products
    Vec3 toLocal(const Vec3& w) const { return Vec3(Dot(w, u), Dot(w, v), Dot(w, n)); }

    // Local -> world: multiply by F = [u v n]
    Vec3 toWorld(const Vec3& l) const { return u * l.x + v * l.y + n * l.z; }
};

// ---------------------------------------------------------------------------
// Eigenvectors: covariance matrix + power iteration
// (A 3x3 stored in the top-left of a Matrix, so mulVec does the 3x3 multiply)
// ---------------------------------------------------------------------------
inline Matrix covariance(const std::vector<Vec3>& points)
{
    Vec3 mean;
    for (const Vec3& p : points) mean += p;
    mean /= (float)points.size();

    Matrix C;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
        {
            float sum = 0;
            for (const Vec3& p : points)
                sum += (p.v[i] - mean.v[i]) * (p.v[j] - mean.v[j]);
            C.a[i][j] = sum / (points.size() - 1);
        }
    return C;
}

// Finds the largest eigenvector and returns its eigenvalue
inline float powerIteration(const Matrix& A, Vec3& eigenvector, int iterations = 100)
{
    Vec3 v = Vec3(1, 1, 1).normalize();   // any starting vector
    for (int i = 0; i < iterations; i++)
        v = A.mulVec(v).normalize();
    eigenvector = v;
    return Dot(v, A.mulVec(v)) / Dot(v, v);
}

class Colour
{
public:
    float r, g, b, a;

    Colour() : r(0), g(0), b(0), a(1) {}
    Colour(float _r, float _g, float _b, float _a = 1.0f) : r(_r), g(_g), b(_b), a(_a) {}

    // Note: Colour(255, 0, 0) with plain ints is ambiguous - cast to unsigned char.
    Colour(unsigned char _r, unsigned char _g, unsigned char _b, unsigned char _a = 255)
        : r(_r / 255.0f), g(_g / 255.0f), b(_b / 255.0f), a(_a / 255.0f) {}

    Colour operator+(const Colour& o) const { return Colour(r + o.r, g + o.g, b + o.b, a + o.a); }
    Colour operator*(const Colour& o) const { return Colour(r * o.r, g * o.g, b * o.b, a * o.a); }
    Colour operator*(float s) const { return Colour(r * s, g * s, b * s, a * s); }
    Colour operator/(float s) const { return Colour(r / s, g / s, b / s, a / s); }
};