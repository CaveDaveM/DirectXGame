#pragma once
#include <vector>
#include <cfloat>
#include <cmath>
#include "Maths.hpp"

struct AABB
{
    Vec3 min = Vec3( FLT_MAX,  FLT_MAX,  FLT_MAX);
    Vec3 max = Vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

    void expand(const Vec3& p)
    {
        min.x = fminf(min.x, p.x); max.x = fmaxf(max.x, p.x);
        min.y = fminf(min.y, p.y); max.y = fmaxf(max.y, p.y);
        min.z = fminf(min.z, p.z); max.z = fmaxf(max.z, p.z);
    }
};

inline AABB MakeAABB(const Vec3& centre, const Vec3& half)
{
    AABB aabb;
    aabb.min = centre - half;
    aabb.max = centre + half;
    return aabb;
}

inline AABB ToWorld(const AABB& local, const Matrix& w)
{
    Vec3 c = (local.min + local.max) * 0.5f;
    Vec3 e = (local.max - local.min) * 0.5f;

    Vec3 nc = w.mulPoint(c);

    Vec3 ne(fabsf(w.a[0][0]) * e.x + fabsf(w.a[0][1]) * e.y + fabsf(w.a[0][2]) * e.z,
        fabsf(w.a[1][0]) * e.x + fabsf(w.a[1][1]) * e.y + fabsf(w.a[1][2]) * e.z,
        fabsf(w.a[2][0]) * e.x + fabsf(w.a[2][1]) * e.y + fabsf(w.a[2][2]) * e.z);

    AABB b;
    b.min = nc - ne;
    b.max = nc + ne;
    return b;
}

inline bool Intersects(const AABB& a, const AABB& b)
{
    // checking each intersect 
    if (a.max.x < b.min.x || a.min.x > b.max.x)
    {
        return false;
    }
    if (a.max.y < b.min.y || a.min.y > b.max.y)
    {
        return false;
    }
    if (a.max.z < b.min.z || a.min.z > b.max.z)
    {
        return false;
    }
    return true;
}

inline bool HitsAny(const AABB& box, const std::vector<AABB>& colliders)
{
    for (const AABB& c : colliders)
    {
        if (Intersects(box, c))
        {
            return true;
        }
    }
    return false;
}

inline AABB MakeAABBMinMax(const Vec3& lo, const Vec3& hi)
{
    AABB b;
    b.min = lo;
    b.max = hi;
    return b;
}