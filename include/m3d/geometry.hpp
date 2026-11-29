#pragma once
#include <cassert>
#include "vec3.hpp"

namespace m3d
{
    struct Ray
    {
        Vec3 o{};
        Vec3 d{};

        constexpr Ray() = default;
        constexpr Ray(Vec3 origin, Vec3 D) : o(origin), d(D) {}
    };

    struct Segment
    {
        Vec3 a{};
        Vec3 b{};
        Vec3 d{};

        constexpr Segment() = default;
        constexpr Segment(const Vec3 &p1, const Vec3 &p2) : a(p1), b(p2), d(p2 - p1) {}
    };

    constexpr Vec3 closest_point_on_segment(const Vec3 &point, const Segment &segment, f32 &t)
    {
        const f32 dot_d = dot(segment.d, segment.d);
        if (dot_d == 0.0f)
        {
            t = 0.0f;
            return segment.a;
        }

        t = dot(point - segment.a, segment.d) / dot_d;

        if (t < 0.0f)
        {
            t = 0.0f;
            return segment.a;
        }
        else if (t > 1.0f)
        {
            t = 1.0f;
            return segment.b;
        }

        return segment.a + t * segment.d;
    }

    struct AABB
    {
        Vec3 min{};
        Vec3 max{};

        constexpr AABB() = default;
        constexpr AABB(Vec3 minimum, Vec3 maximum) : min(minimum), max(maximum) {}
    };

    constexpr bool aabb_contains_point(const AABB &box, const Vec3 &point)
    {
        assert(box.min.x <= box.max.x && box.min.y <= box.max.y && box.min.z <= box.max.z);

        for (int i{0}; i < 3; i++)
        {
            if (point[i] < box.min[i] || point[i] > box.max[i])
            {
                return false;
            }
        }

        return true;
    }

    constexpr bool aabb_overlap(const AABB &a, const AABB &b)
    {
        assert(a.min.x <= a.max.x && a.min.y <= a.max.y && a.min.z <= a.max.z);
        assert(b.min.x <= b.max.x && b.min.y <= b.max.y && b.min.z <= b.max.z);

        for (int i{0}; i < 3; i++)
        {
            if (a.max[i] < b.min[i] || b.max[i] < a.min[i])
            {
                return false;
            }
        }

        return true;
    }

    struct Sphere
    {
        Vec3 c{};
        f32 r{};

        constexpr Sphere() = default;
        constexpr Sphere(Vec3 center, f32 radius) : c(center), r(radius) {}
    };

    struct Plane
    {
        Vec3 n{}; // normal
        f32 k{};  // dot(n,q), q es un punto del plano

        constexpr Plane() = default;
        constexpr Plane(Vec3 normal, Vec3 point) : n(normal), k(dot(normal, point)) {}
        constexpr Plane(Vec3 normal, f32 k_parameter) : n(normal), k(k_parameter) {}
    };
}
