#pragma once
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

    struct AABB
    {
        Vec3 min{};
        Vec3 max{};

        constexpr AABB() = default;
        constexpr AABB(Vec3 minimum, Vec3 maximum) : min(minimum), max(maximum) {}
    };

}
