#include <catch2/catch_test_macros.hpp>
#include <m3d/mat4.hpp>

TEST_CASE("Construccion matriz", "[mat4]")
{
    m3d::Mat4 m = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    REQUIRE(m.cols[0][0] == 1);
    REQUIRE(m.cols[1][1] == 1);
    REQUIRE(m.cols[2][2] == 1);
    REQUIRE(m.cols[3][3] == 2);
    REQUIRE(m.cols[1][3] == 3);

    m3d::Mat4 identity{};
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (j == i)
            {
                REQUIRE(identity.cols[i][j] == 1.0f);
            }
            else
            {
                REQUIRE(identity.cols[i][j] == 0.0f);
            }
        }
    }

    REQUIRE(m3d::Mat4{} == m3d::identity());
}

TEST_CASE("Operaciones matriz", "[mat4]")
{
    m3d::Mat4 m = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Vec4 v = {1, 2, -1, 3};

    m3d::Vec4 rv = {14, -5, 4, 11};
    REQUIRE(m3d::nearly_equal(m * v, rv));

    m3d::Mat4 m2 = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};
    m3d::Mat4 rm = {{16, -3, 8, 9}, {-2, 7, 2, -3}, {-5, 6, 1, -5}, {9, 6, 2, 11}};
    REQUIRE(m3d::nearly_equal(m * m2, rm));
}

TEST_CASE("Propiedades matriz", "[mat4]")
{
    m3d::Mat4 A = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Mat4 B = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};
    m3d::Mat4 C = {{1.4f, -3.2f, 0.0f, 1.4f}, {-2.5f, 11.7f, -4.2f, -5.1f}, {-5.0f, 6.0f, 1.2f, -0.5f}, {9.9f, 6.6f, 2.2f, 11.0f}};
    m3d::Vec4 v = {1, 2, -1, 3};

    REQUIRE(nearly_equal((A * B) * C, A * (B * C)));
    REQUIRE(nearly_equal((A * B) * v, A * (B * v)));
    REQUIRE_FALSE(nearly_equal(A * B, B * A));

    m3d::Mat4 identity{};
    REQUIRE(nearly_equal(identity, m3d::identity()));
}
