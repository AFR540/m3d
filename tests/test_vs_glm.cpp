#include <catch2/catch_test_macros.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <m3d/vec3.hpp>
#include <m3d/vec4.hpp>
#include <m3d/mat4.hpp>

namespace
{
    constexpr m3d::Vec3 to_m3d(const glm::vec3 &glmV)
    {
        return m3d::Vec3{glmV.x, glmV.y, glmV.z};
    }

    constexpr glm::vec3 to_glm(const m3d::Vec3 &m3dV)
    {
        return glm::vec3{m3dV.x, m3dV.y, m3dV.z};
    }

    constexpr m3d::Vec4 to_m3d(const glm::vec4 &glmV)
    {
        return m3d::Vec4{glmV.x, glmV.y, glmV.z, glmV.w};
    }

    constexpr glm::vec4 to_glm(const m3d::Vec4 &m3dV)
    {
        return glm::vec4{m3dV.x, m3dV.y, m3dV.z, m3dV.w};
    }

    constexpr m3d::Mat4 to_m3d(const glm::mat4 &glmM)
    {
        return m3d::Mat4{to_m3d(glmM[0]), to_m3d(glmM[1]), to_m3d(glmM[2]), to_m3d(glmM[3])};
    }

    constexpr glm::mat4 to_glm(const m3d::Mat4 &m3dM)
    {
        return glm::mat4{to_glm(m3dM.cols[0]), to_glm(m3dM.cols[1]), to_glm(m3dM.cols[2]), to_glm(m3dM.cols[3])};
    }
}

TEST_CASE("GLM: comparacion LookAt", "[vs_glm]")
{
    struct Camera
    {
        m3d::Vec3 eye, center, up;
    };
    // Los casos triviales y los dos sin simetrias de test_mat4, mas up no unitario y una camara cualquiera
    const Camera cameras[] = {
        {{0, 0, 5}, {0, 0, 0}, {0, 1, 0}},
        {{5, 0, 0}, {0, 0, 0}, {0, 1, 0}},
        {{4, 0, 3}, {0, 0, 0}, {0, 1, 0}},
        {{1, 2, 3}, {4, -1, 0}, {0, 1, 0}},
        {{1, 2, 3}, {4, -1, 0}, {0, 5, 0}},
        {{-2, 3, -1}, {1, 0, 2}, {1, 1, 0}},
    };

    for (const Camera &c : cameras)
    {
        const m3d::Mat4 expected = to_m3d(glm::lookAt(to_glm(c.eye), to_glm(c.center), to_glm(c.up)));

        REQUIRE(nearly_equal(m3d::look_at(c.eye, c.center, c.up), expected));
    }
}
