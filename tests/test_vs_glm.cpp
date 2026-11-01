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

TEST_CASE("GLM: comparacion perspective", "[vs_glm]")
{
    struct Perspective
    {
        m3d::f32 fov_y, aspect, z_near, z_far;
    };

    const Perspective pData[] = {
        {m3d::radians(90.0f), 2.0f, 1.0f, 100.0f},
        {m3d::radians(40.0f), 1.5f, 1.0f, 60.0f},
        {m3d::radians(120.0f), 3.0f, 2.0f, 10.0f},
        {m3d::radians(90.0f), 3.0f, 1.0f, 100.0f},
        {m3d::radians(90.0f), 1.0f, 1.0f, 50.0f},
        {m3d::radians(20.0f), 3.5f, 10.0f, 30.0f},
        {m3d::radians(90.0f), 0.3f, 10.0f, 30.0f},
        {m3d::radians(20.0f), 0.5f, 10.0f, 30.0f},
        {m3d::radians(130.0f), 0.9f, 100.0f, 101.0f},
    };

    const m3d::Vec4 points[] = {
        {2.0f, 3.0f, -1.0f, 1.0f},
        {1.0f, 1.0f, -1.0f, 1.0f},
        {2.6f, 5.0f, -3.0f, 1.0f},
        {4.0f, 6.0f, -2.0f, 1.0f},
        {6.0f, 9.0f, -3.0f, 1.0f},
        {2.0f, 1.0f, -12.0f, 1.0f},
    };

    for (const Perspective &perspective : pData)
    {
        const m3d::Mat4 pers_m3d = m3d::perspective(perspective.fov_y, perspective.aspect, perspective.z_near, perspective.z_far);
        const glm::mat4 pers_glm = glm::perspective(perspective.fov_y, perspective.aspect, perspective.z_near, perspective.z_far);
        REQUIRE(nearly_equal(pers_m3d, to_m3d(pers_glm)));
        for (const m3d::Vec4 &point : points)
        {
            const glm::vec4 point_glm = to_glm(point);

            const m3d::Vec4 p_prima_m3d = pers_m3d * point;
            const glm::vec4 p_prima_glm = pers_glm * point_glm;

            REQUIRE(nearly_equal(p_prima_m3d, to_m3d(p_prima_glm)));
        }
    }
}

TEST_CASE("GLM: comparacion orthographic", "[vs_glm]")
{
    struct OrthoData
    {
        const m3d::f32 left, right, bottom, top, z_near, z_far;
    };

    const OrthoData data[] = {
        {1.0f, 10.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {3.0f, 10.0f, 14.0f, 30.f, 1.0f, 50.0f},
        {21.0f, 50.0f, 121.0f, 60.f, 1.0f, 50.0f},
        {10.0f, 20.0f, 11.0f, 60.f, 200.0f, 250.0f},
        {12.4f, 15.0f, 1.0f, 60.f, 1.0f, 10.0f},
        {53.2f, 10.0f, 1.0f, 2.f, 10.0f, 100.0f},
        {4.0f, 10.0f, 5.0f, 10.f, 10.0f, 20.0f},
        {100.0f, 200.0f, 6.0f, 10.f, 5.0f, 10.0f},
        {12.0f, 10.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {12.0f, 1.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {-10.0f, 10.0f, -5.0f, 5.0f, 1.0f, 100.0f},
        {-4.0f, 4.0f, -3.0f, 3.0f, 0.0f, 50.0f},
        {-4.0f, 4.0f, -3.0f, 3.0f, -20.0f, 20.0f}};

    for (const OrthoData &d : data)
    {
        const m3d::Mat4 ortho_m3d = m3d::orthographic(d.left, d.right, d.bottom, d.top, d.z_near, d.z_far);
        const glm::mat4 ortho_glm = glm::ortho(d.left, d.right, d.bottom, d.top, d.z_near, d.z_far);

        REQUIRE(nearly_equal(ortho_m3d, to_m3d(ortho_glm)));
    }
}
